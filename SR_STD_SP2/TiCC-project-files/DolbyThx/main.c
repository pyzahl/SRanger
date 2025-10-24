/*
 * thx-vu-meter -- A volume units meter for esd
 * Copyright (C) 1998 Gregory McLean
 * Copyright (C) 2003 Percy Zahl, added Thx surround channel watch, used by SRanger DSP
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the Free
 * Software Foundation, Inc., 59 Temple Place - Suite 330, Cambridge, MA 
 * 02139, USA.
 *
 * Modified April 9 1999, by Dave J. Andruczyk to fix time sync problems
 * now it should be pretty much perfectly in sync with the audio.  Adjust
 * the "lag" variable below to taste if you don't like it...  Utilized
 * code from "extace" to get the desired effects..
 * 
 * Small additions April 14th 1999, by Dave J. Andruczyk to fix the missing 
 * peaks problem that happened with quick transients not showin on the vu-meter.
 * Now it will catch pretty much all of them.
 * 
 * Eye candy!
 */
#include <config.h>
#include <gnome.h>
#include <esd.h>
#include <gtkledbar.h>
#include <sys/time.h>
#include <signal.h>
#include <fcntl.h>

gint sound = -1;
gint sranger = -1;

unsigned short magic[64];

#define RATE   44100
typedef struct _vumeter {
    gdouble      l_level;
    gdouble      r_level;
    gdouble      dsp_l_level;
    gdouble      dsp_r_level;
    gdouble      dsp_cb_level;
    gdouble      dsp_sub_level;
    gdouble      dsp_ss_level;
    gdouble      dsp_sg_level;
    gdouble      dsp_sr_level;
    gint         esd_stat;
    gint         meter_stat;
}vumeter;

/* A fairly good size buffer to keep resource (cpu) down */
#define NSAMP  2048
#define BUFS  8
short        aubuf[BUFS][NSAMP];
GtkWidget   *dial[9];
gchar       *labels[9] = { "L-esd", "R-esd", "L-DSP", "R-DSP", "Center", "Subwoofer", "SSignal", "Surround", "SGain" };
GtkWidget   *window;
gchar       *esd_host = NULL;
gint 	    curbuf = 0;
gint 	    lag = 2;
gint 	    locount = 0;
gint 	    plevel_l = 0;
gint 	    plevel_r = 0;
gint        maxlevel = 25600;


/* function prototypes to make gcc happy: */
void update (void);
char *itoa (int i);
void open_sound (void);
void update_levels (gpointer data);
gint  update_display (gpointer data);
void  handle_read (gpointer data, gint source, GdkInputCondition condition);

void sig_alarm (int sig)
{
    led_bar_light_percent (dial[0], (0.0));
    led_bar_light_percent (dial[1], (0.0));
    led_bar_light_percent (dial[2], (0.0));
    led_bar_light_percent (dial[3], (0.0));
    led_bar_light_percent (dial[4], (0.0));
    led_bar_light_percent (dial[5], (0.0));
    led_bar_light_percent (dial[6], (0.0));
    led_bar_light_percent (dial[7], (0.0));
    led_bar_light_percent (dial[8], (0.0));
}

char 
*itoa (int i)
{
    static char ret[ 30 ];
    sprintf (ret, "%d", i);
    return ret;
}

/* byte swap big/little endian */
void swap (short *addr){
	unsigned short temp1, temp2;
	temp1 = temp2 = *addr;
	*addr = ((temp2 & 0xFF) << 8) | ((temp1 >> 8) & 0xFF);
}

static gint
save_state (GnomeClient *client, gint phase, GnomeRestartStyle save_style,
	    gint shutdown, GnomeInteractStyle inter_style, gint fast,
	    gpointer client_data)
{
    gchar *prefix= gnome_client_get_config_prefix (client);
    gchar *argv[]= { "rm", "-r", NULL };  
    gint   xpos;
    gint   ypos;

    gnome_config_push_prefix (prefix);

    gdk_window_get_geometry (window->window, &xpos, &ypos, NULL, NULL, NULL);
    gnome_config_set_int ("Geometry/x", xpos);
    gnome_config_set_int ("Geometry/y", ypos);

    gnome_config_pop_prefix ();
    gnome_config_sync();

    argv[2]= gnome_config_get_real_path (prefix);
    gnome_client_set_discard_command (client, 3, argv);

    return TRUE;
}

void 
open_sound (void)
{
    sound = esd_monitor_stream (ESD_BITS16|ESD_STEREO|ESD_STREAM|ESD_PLAY,
				RATE, esd_host, "volume_meter");
    if (sound < 0)
    { /* TPG: Make a friendly error dialog if we can't open sound */
			GtkWidget *box;
			box = gnome_error_dialog(_("Cannot connect to sound daemon.\nPlease run 'esd' at a command prompt."));
			gnome_dialog_run(GNOME_DIALOG(box));
			// exit(1);
    }
	
	sranger = open ("/dev/sranger0", O_RDWR);
	if (sranger < 0)
	{
			GtkWidget *box;
			box = gnome_error_dialog(_("Cannot connect to sranger.\nPlease connect USB and load module."));
			gnome_dialog_run(GNOME_DIALOG(box));
			exit(1);
	}

#define FB_THX_MAGIC_ADR 0x4000
#define FB_THX_MAGIC     0xEE01
#define SRANGER_SEEK_DATA_SPACE 1

#define FB_THX_SOFT_ID   0x1003 /* FB_THX sofware id */

  // now read magic struct data
  lseek (sranger, FB_THX_MAGIC_ADR, SRANGER_SEEK_DATA_SPACE);
  read (sranger, magic, sizeof (magic)); 
  
  if (magic[0] != FB_THX_MAGIC || magic[4] != FB_THX_SOFT_ID)
  {
		  GtkWidget *box;
		  box = gnome_error_dialog(_("Error, DSP Magic or SoftID is wrong or host is not PPC."));
		  gnome_dialog_run(GNOME_DIALOG(box));
		  exit(1);
  }
}

void
update_levels(gpointer data)
{
	short dspdata[7];
    vumeter  *meter;
    gint buf;
    register gint i;
    register short val_l, val_r;
    static unsigned short bigl, bigr;

    meter = (vumeter *)data;
    meter->meter_stat = FALSE;

    curbuf++;
    if(curbuf >= BUFS)
	curbuf = 0;
    buf = ((BUFS*2)+curbuf-lag)%BUFS;
    if((curbuf%2)>0)
	return; 
    
    bigl = bigr = 0;
    for (i = 0; i < NSAMP/2;i++)
    {
	val_l = abs (aubuf[curbuf][i]);
	i++;
	val_r = abs (aubuf[curbuf][i]);
	bigl = (val_l > bigl) ? val_l : bigl;
	bigr = (val_r > bigr) ? val_r : bigr;
    }
    bigl /= (NSAMP/8);
    bigr /= (NSAMP/8);
    meter->l_level = bigl / 100.0;
    meter->r_level = bigr / 100.0;

    led_bar_light_percent (dial[0], meter->l_level);
    led_bar_light_percent (dial[1], meter->r_level);

    meter->meter_stat = TRUE;

    /* updates display RIGHT AWAY if a new
       peak has arrived.  Fixes the "lost
       peaks" problem that happens with fast
       transient music. Also reduced the MAIN
       update rate to lower cpu use. Makes it 
       work a bit better too.. */

    if(plevel_l != meter->l_level)
    {
	update_display(meter);
	goto done;
    }

    if(plevel_r != meter->r_level)
    {
	update_display(meter);
    }
done:

    plevel_l = meter->l_level;
    plevel_r = meter->r_level;

}



void 
handle_read (gpointer data, gint source, GdkInputCondition condition)
{
    static gint pos = 0;
    static gint to_get = NSAMP*2;
    static gint count;

    count = read(source, aubuf[curbuf] + pos, to_get);
    if (count <0)
      exit(1);		/* no data */
    else
    {
	pos += count;
	to_get -= count;
    }
    if (to_get == 0)
    {
	to_get = NSAMP*2;
	pos = 0;
	update_levels(data);
    }

}
gint
update_display (gpointer data)
{
	short dspdata[14];
	short dspdynp[14];

    vumeter  *meter;
    meter = (vumeter *)data;

    if(!meter->meter_stat){
			meter->l_level = (meter->l_level >= 0.0) ? meter->l_level - 1.0 : 0.0;
			meter->r_level = (meter->r_level >= 0.0) ? meter->r_level - 1.0 : 0.0;
			
			led_bar_light_percent (dial[0], meter->l_level);
			led_bar_light_percent (dial[1], meter->r_level);
    }

	// read DSP settings, channel-max and reset peaks
	lseek (sranger, magic[13], 1);
	read (sranger, dspdynp, sizeof (dspdynp)); 
	// read channel data
	lseek (sranger, magic[11], 1);
	read (sranger, dspdata, sizeof (dspdata)); 
	meter->dsp_l_level  = abs(dspdata[1])/(double)maxlevel; // Left in
	meter->dsp_r_level  = abs(dspdata[3])/(double)maxlevel; // Right in
	meter->dsp_cb_level = abs(dspdata[5])/(double)maxlevel; // Center/Sub out
	meter->dsp_sub_level = abs(dspdata[6])/(double)maxlevel; // Center/Sub out
	meter->dsp_ss_level = dspdata[7+1]/(double)dspdynp[0]; // Surround strength
	meter->dsp_sg_level = abs(dspdata[7+3])/(double)maxlevel; // Surround Gain from dynamic expander
	meter->dsp_sr_level = abs(dspdata[7+5])/(double)maxlevel; // plain Surround signal
//	printf("L%6d R%6d Sub%6d SS%6d SG%6d SR%6d\n",dspdata[1],dspdata[3],dspdata[5],dspdata[7+1],dspdata[7+3],dspdata[7+5]);
	// reset peak data
	dspdata[1] = dspdata[3] = dspdata[5] = dspdata[6] = 0;
	dspdata[7+1] = dspdata[7+3] = dspdata[7+5] = 0;
	lseek (sranger, magic[11], 1);
	write (sranger, dspdata, sizeof (dspdata)); 

	led_bar_light_percent (dial[2], meter->dsp_l_level); // Left
	led_bar_light_percent (dial[3], meter->dsp_r_level); // Right
	led_bar_light_percent (dial[4], meter->dsp_cb_level); // Center/Bass (Sub)
	led_bar_light_percent (dial[5], meter->dsp_sub_level); // Center/Bass (Sub)
	led_bar_light_percent (dial[6], meter->dsp_sr_level); // Surround Signal (plain)
	led_bar_light_percent (dial[7], meter->dsp_ss_level); // Surround Strength (Int.Phase)
	led_bar_light_percent (dial[8], meter->dsp_sg_level); // Surround Gain (dyn.expander)

    return TRUE;
}

int 
main (int argc, char *argv[])
{
    GnomeClient   *client;
    GtkWidget     *hbox,*meterbox,*lab;
    GtkWidget     *frame;
    vumeter       *meter;
    gint          time_id;
    gint          i;
    gint          session_xpos = -1;
    gint          session_ypos = -1;
    gint          orient = 0;
    gint          update_ms = 50;

    struct poptOption options[] = 
    {
	{ NULL, 'x', POPT_ARG_INT, NULL, 0, 
	  N_("Specify the X position of the meter."), 
	  N_("X-Position") },
	{ NULL, 'y', POPT_ARG_INT, NULL, 0, 
	  N_("Specify the Y position of the meter."), 
	  N_("Y-Position") },
	{ NULL, 's', POPT_ARG_STRING, NULL, 0, 
	  N_("Connect to the esd server on this host."), 
	  N_("ESD Server Host") },
	{ NULL, 'v', POPT_ARG_NONE, NULL, 0, 
	  N_("Open a vertical version of the meter."), NULL },
	{ NULL, 'u', POPT_ARG_INT, NULL, 0, 
	  N_("Specify meter update period in ms, 50ms is default."), N_("Update period [ms]") },
	{ NULL, 'm', POPT_ARG_INT, NULL, 0, 
	  N_("Specify Max Level for audio signals (32767 is max, 25600 is default)."), N_("Max Level") },
	{ NULL, '\0', 0, NULL, 0 }
    };
    options[0].arg = &session_xpos;
    options[1].arg = &session_ypos;
    options[2].arg = &esd_host;
    options[3].arg = &orient;
    options[4].arg = &update_ms;
    options[5].arg = &maxlevel;

//    bindtextdomain (PACKAGE, GNOMELOCALEDIR);
//    textdomain (PACKAGE);
    gnome_init_with_popt_table ("THX Volume Meter", "0.1", argc, argv, options, 
				0, NULL);
    if (esd_host)
	g_print (_("Host is %s\n"), esd_host);
    meter = g_malloc0 (sizeof (vumeter));
    client = gnome_master_client ();
    gtk_object_ref (GTK_OBJECT (client));
    gtk_object_sink (GTK_OBJECT (client));
    gtk_signal_connect (GTK_OBJECT (client), "save_yourself",
			GTK_SIGNAL_FUNC (save_state), argv[0]);
    gtk_signal_connect (GTK_OBJECT (client), "die",
			GTK_SIGNAL_FUNC (gtk_main_quit), argv[0]);

    if (gnome_client_get_flags (client) & GNOME_CLIENT_RESTORED)
    {
	gnome_config_push_prefix (gnome_client_get_config_prefix (client));

	session_xpos = gnome_config_get_int ("Geometry/x");
	session_ypos = gnome_config_get_int ("Geometry/y");

	gnome_config_pop_prefix ();
    }

    window = gtk_window_new (GTK_WINDOW_TOPLEVEL);
//    gnome_window_icon_set_from_file (GTK_WINDOW (window),
//				     GNOME_ICONDIR"/gnome-vumeter.png");
    gtk_window_set_title (GTK_WINDOW (window), _("THX Volume Meter"));
    if (session_xpos >=0 && session_ypos >= 0)
	gtk_widget_set_uposition (window, session_xpos, session_ypos);

    gtk_signal_connect (GTK_OBJECT (window), "destroy",
			GTK_SIGNAL_FUNC (gtk_main_quit), NULL);
    gtk_signal_connect (GTK_OBJECT (window), "delete_event",
			GTK_SIGNAL_FUNC (gtk_main_quit), NULL);

    frame = gtk_frame_new (NULL);
    gtk_frame_set_shadow_type (GTK_FRAME (frame), GTK_SHADOW_IN);
    gtk_container_border_width (GTK_CONTAINER (frame), 4);
    gtk_container_add (GTK_CONTAINER (window), frame);

    if ( !orient )
			hbox = gtk_vbox_new (FALSE, 5);
    else
			hbox = gtk_hbox_new (FALSE, 5);
    gtk_container_border_width (GTK_CONTAINER (hbox), 5);
    gtk_container_add (GTK_CONTAINER (frame), hbox);
    for (i = 0; i < 9; i++){
			if ( !orient )
					meterbox = gtk_hbox_new (FALSE, 0);
			else
					meterbox = gtk_vbox_new (FALSE, 0);

			lab = gtk_label_new (labels[i]);
			gtk_widget_set_usize (lab, 50, -1);
			gtk_box_pack_start (GTK_BOX (meterbox), lab, FALSE, FALSE, 0);

			dial[i] = led_bar_new (25, orient, FALSE);
			gtk_box_pack_start (GTK_BOX (meterbox), dial[i], FALSE, FALSE, 0);
			gtk_box_pack_start (GTK_BOX (hbox), meterbox, FALSE, FALSE, 0);
    }
    gtk_widget_show_all (window);
    open_sound();

    if(sound > 0){ /* TPG: Make sure we have a valid fd... */
			fcntl(sound, F_SETFL, O_NONBLOCK);
			gdk_input_add (sound, GDK_INPUT_READ, handle_read, meter);
	} else
			time_id = gtk_timeout_add (update_ms, (GtkFunction)update_display, meter);

    gtk_main ();
    gtk_object_unref (GTK_OBJECT (client));

    if(!(sound > 0)) /* TPG: Make sure we not have a valid fd... */
			gtk_timeout_remove (time_id);

    g_free (meter);
    return 0;
}
