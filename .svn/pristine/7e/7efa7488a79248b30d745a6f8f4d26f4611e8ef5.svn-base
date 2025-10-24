/* Gxsm - Gnome X Scanning Microscopy Project
 * universal STM/AFM/SARLS/SPALEED/... controlling and
 * data analysis software
 *
 * DSP tools for Linux
 *
 * Copyright (C) 1999,2000,2001 Percy Zahl
 *
 * Authors: Percy Zahl <zahl@users.sf.net>
 * WWW Home: http://gxsm.sf.net
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307, USA.
 */

/* -*- Mode: C++; indent-tabs-mode: nil; c-basic-offset: 8 c-style: "K&R" -*- */

#include <glib.h>
#include <gtk/gtk.h>
#include <gconf/gconf-client.h>

#include "srdsp_gtk_minidbg.h"

/*
 *   To compile this example:
 * 
 * # gcc pkg-config --libs --cflags gtk+-2.0 gconf-2.0 gconf-example.c -o gconf-example
 *         
 */


#define PATH "/apps/GNOMEnclature/gconf_example"
#define KEY "/apps/GNOMEnclature/gconf_example/my_option"

#if 0

/* Update the GConf key when the user toggles the check button. */
static void
button_toggled_cb (GtkWidget *button, gpointer data)
{
	GConfClient *client;
	gboolean     value;

	client = gconf_client_get_default ();

	value = gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (button));

	gconf_client_set_bool (client, KEY, value, NULL);
}

/* This is called when our key is changed. */
static void
gconf_notify_func (GConfClient *client,
		   guint        cnxn_id,
		   GConfEntry  *entry,
		   gpointer     user_data)
{
	GtkWidget   *check_button = GTK_WIDGET (user_data);
	GConfValue  *value;
	gboolean     checked;
	
	value = gconf_entry_get_value (entry);

	checked = gconf_value_get_bool (value);

	/* Update the check button accordingly. */
	gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (check_button),
				      checked);
}

#endif

int main(int argc, char **argv)
{
        GtkWidget   *window;
	GtkWidget   *check_button;
	GConfClient *client;
	gboolean     value=0;
	
        gtk_init (&argc, &argv);

//	client = gconf_client_get_default ();
	
        window = gtk_window_new (GTK_WINDOW_TOPLEVEL);
        g_signal_connect (G_OBJECT (window), "destroy",
                          gtk_main_quit, NULL);

	/* Get the initial value from GConf. */
//	value = gconf_client_get_bool (client, KEY, NULL);
	
	check_button = gtk_check_button_new_with_label ("My option");
	gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (check_button),
				      value);

//	g_signal_connect (G_OBJECT (check_button), "toggled",
//			  (GCallback) button_toggled_cb, NULL);

        gtk_container_add (GTK_CONTAINER (window), check_button);

        gtk_widget_show_all (window);

#if 0
	/* Add our directory to the list of directories the GConfClient will
	 * watch.
	 */
	gconf_client_add_dir (client,
			      PATH,
			      GCONF_CLIENT_PRELOAD_NONE,
			      NULL);

	/* Listen to changes to our key. */
	gconf_client_notify_add (client,
				 KEY,
				 gconf_notify_func,
				 check_button,
				 NULL,
				 NULL);
#endif
	
        gtk_main ();
        
        return 0;
}

