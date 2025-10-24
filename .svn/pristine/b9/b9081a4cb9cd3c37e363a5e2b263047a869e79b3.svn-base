/* -*- mode: C++ ; c-file-style: "stroustrup" -*- *****************************
 * PlotMM Widget Library
 * Copyright (C) 2004   Andy Thaller
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the LGPL

 * next: GSL for fitting peak:
 * http://www.gnu.org/software/gsl/manual/html_node/Example-programs-for-Nonlinear-Least_002dSquares-Fitting.html
 *****************************************************************************/

#include <plotmm/plot.h>
#include <plotmm/scalediv.h>
#include <plotmm/curve.h>
#include <plotmm/errorcurve.h>
#include <plotmm/symbol.h>
#include <plotmm/paint.h>
#include <plotmm/rectangle.h>

#include <gtkmm/checkbutton.h>
#include <gtkmm/button.h>
#include <gtkmm/box.h>
#include <gtkmm/statusbar.h>
#include <gtkmm/label.h>
#include <gtkmm/adjustment.h>
#include <gtkmm/scale.h>
#include <gtkmm/menuitem.h>
#include <gtkmm/menu.h>
#include <gtkmm/comboboxtext.h>
#include <gtkmm/liststore.h>
#include <glibmm/ustring.h>


#include <gtkmm/window.h>
#include <gtkmm/main.h>

#include <iostream>

#include <locale.h>
#include <libintl.h>
#include <time.h>

#include <climits>    // for limits macrors
#include <iomanip>    // for setfill, setprecision, setw
#include <ios>        // for dec, hex, oct, showbase, showpos, etc.
#include <iostream>   // for cout
#include <sstream>    // for istringstream

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ioctl.h>

# include <complex>
# include <fftw3.h>
#define c_re(c) ((c)[0])
#define c_im(c) ((c)[1])

#define SR_DEVICE "/dev/sranger_mk2_0"

#define VERINT    0x0001
#define VERSION   "20120517-V00.01"

#define CPN(N) ((double)(1LL<<(N))-1.)

static int      timer_intervall = 100;

static gchar    *sr_device = NULL;

static gboolean tune         = FALSE;
static gint     tune_fc      = 32766;
static gint     tune_span    = 40;
static gint     tune_res_mhz = 50;
static gint     tune_int_ms  = 150;

static gboolean scope       = FALSE;
static gint     scope_fps   = 20;
static gint     scope_s1    = 1;
static gint     scope_s2    = 2;
static gint     scope_pA1   = 0;
static gint     scope_pA2   = 0;
static gint     scope_ymin1 = -999999;
static gint     scope_ymax1 = -999999;
static gint     scope_ymin2 = -999999;
static gint     scope_ymax2 = -999999;
static gint     scope_len   = 5000;
static gint     scope_inc   = 1;
static gint     scope_level = 0;
static gboolean scope_trigger = FALSE;

static gboolean step       = FALSE;
static gint     step_amp   = 0; // uV
static gint     step_phase = 0; // mDeg

static gint     PACscopeVersion = VERINT;

static GOptionEntry entries[] = 
{
  { "device", 'd', 0, G_OPTION_ARG_FILENAME, &sr_device, "SRanger device (/dev/sranger_mk2_0)", NULL }, 

  { "tune", 't', 0, G_OPTION_ARG_NONE, &tune, "Resonator Tuning Mode", NULL },
  { "tune_fc", 'F', 0, G_OPTION_ARG_INT, &tune_fc, "Tune F-center [Hz]", "N" },
  { "tune_span", 'S', 0, G_OPTION_ARG_INT, &tune_span, "Tune F-span [Hz]", "N" },
  { "tune_res_mhz", 'T', 0, G_OPTION_ARG_INT, &tune_res_mhz, "Tune F-resoultion [mHz]", "N" },
  { "tune_int_ms", 'D', 0, G_OPTION_ARG_INT, &tune_int_ms, "Tune time/measurement interval [ms]", "N" },

  { "step", 'p', 0, G_OPTION_ARG_NONE, &step, "Controller Closed-Loop Step Response Measurement, set only one of Step Amp or Phase != 0", NULL },
  { "step_amp", 'A', 0, G_OPTION_ARG_INT, &step_amp, "Step Amplitude -- 5000 [uV]", "N" },
  { "step_phase", 'P', 0, G_OPTION_ARG_INT, &step_phase, "Step Phase -- 2000 [mDeg]", "N" },

  { "scope", 's', 0, G_OPTION_ARG_NONE, &scope, "Oszilloscope Mode", NULL },
  { "scope_fps", 'f', 0, G_OPTION_ARG_NONE, &scope_fps, "Scope frame rate [fps]", NULL },
  { "scope_s1", 'a', 0, G_OPTION_ARG_INT, &scope_s1, "Scope Signal 1 (0..3: F64[0..3], 4: Amp_est, 5: Phase, 6: SineOut0, 7: In Filt)", "N" },
  { "scope_s2", 'b', 0, G_OPTION_ARG_INT, &scope_s2, "Scope Signal 2 (0..3: F64[0..3], 4: Amp_est, 5: Phase, 6: SineOut0, 7: In Filt)", "N" },
  { "scope_ymin1", 'q', 0, G_OPTION_ARG_INT, &scope_ymin1, "Scope Ymin Signal 1, -999999=auto", "N" },
  { "scope_ymax1", 'w', 0, G_OPTION_ARG_INT, &scope_ymax1, "Scope Ymax Signal 1, -999999=auto", "N" },
  { "scope_ymin2", 'e', 0, G_OPTION_ARG_INT, &scope_ymin2, "Scope Ymin Signal 2, -999999=auto", "N" },
  { "scope_ymax2", 'r', 0, G_OPTION_ARG_INT, &scope_ymax2, "Scope Ymax Signal 2, -999999=auto", "N" },
  { "scope_len", 'N', 0, G_OPTION_ARG_INT, &scope_len, "Scope Signal Length (1..20000)", "N" },
  { "scope_inc", 'I', 0, G_OPTION_ARG_INT, &scope_len, "Scope Signal Increment (rel time base)", "N" },
  { "scope_level", 'L', 0, G_OPTION_ARG_INT, &scope_len, "Scope Signal Level for Trigger [mV]", "N" },
  { "scope_trigger", 'j', 0, G_OPTION_ARG_NONE, &scope_trigger, "Scope Trigger Enable", NULL },

  { "version", 'V', 0, G_OPTION_ARG_NONE, &PACscopeVersion, VERSION, "N" },
  { NULL }
};


const gchar *signal_name[] = { 
    "Filter64Out[0]: ResFreq [Hz]",
    "Filter64Out[1] LP: ResPhase [deg]",
    "Filter64Out[2] LP: ResAmp [mV]",
    "Filter64Out[3] LP: ExecAmp [mV]",
    "Amp. Estimation [mV]",
    "Phase [deg]",
    "SineOut0 [mV]",
    "SignalIn Filt. [mV]",
    "cb_Ic",
    "Zneg",
    "Iiir",
    "Iavg",
    "Irms",
    "delta",
    "Xs",
    "Ys",
    "Zo",
    "Xsr",
    "Ysr",
    "IN0",
    "OUT0",
    "IN1",
    "OUT1",
    "IN2",
    "OUT2",
    "IN3",
    "OUT3",
    "IN4",
    "OUT4",
    "IN5",
    "OUT5",
    "IN6",
    "OUT6",
    "IN7",
    "OUT7",
    "USER-ADDRESS",
    NULL
};
#define USER_ADDRESS 35

const gint64 signal_address[] = {
    0,0,0,0, 0,0,0,0, // use PAC lib sym lookup
    -1
};

const gchar *signal_unit[] = { 
    "Hz",
    "deg",
    "mV",
    "mV",
    "mV",
    "deg",
    "mV",
    "mV",
    "cb_Ic",
    "Zneg V",
    "Iiir V",
    "Iavg V",
    "Irms V",
    "delta V",
    "Xs V",
    "Ys V",
    "Zo V",
    "Xsr V",
    "Ysr V",
    "N/A",
    "N/A",
    "N/A",
    "N/A",
    "N/A",
    "N/A",
    "N/A",
    "N/A",
    "N/A",
    "N/A",
    "N/A",
    "N/A",
    "N/A",
    "N/A",
    "N/A",
    "N/A",
    "N/A",
    NULL
};

double f0func(double qf15){
    if (qf15 > 0)
	return (-log (qf15 / 32767.) / (2.*M_PI/75000.)); // f0 in Hz
    else
	return 75000.; // FBW
}

double signal_scale_factor[] = { 
    150000./(CPN(29)*2.*M_PI), // Excit. Freq
    180./(CPN(29)*M_PI), // ResPhase
    10e3/CPN(29), // ResAmp LP
    10e3/CPN(29), // ExecAmp LP
    10e3/CPN(29), // amp_est
    180./(CPN(29)*M_PI), // phase
    10e3/CPN(29), // SineOut0
    10e3/CPN(29), // InputFiltered
    (CPN(15))/(2.*M_PI/75000.), // -- cb_Ic --> to get Hz must use f0func
    10./CPN(31), // -- Zneg
    10./CPN(31), // -- Iiir
    10./CPN(31), // -- Iavg
    10./CPN(31), // -- Irms
    10./CPN(31), // -- delta
    10./CPN(31), // -- Xs
    10./CPN(31), // -- Ys
    10./CPN(31), // -- Zo
    10./CPN(31), // -- Xsr
    10./CPN(31), // -- Ysr
    1., //0 N/A
    1., //0 N/A
    1., //1 N/A
    1., //1 N/A
    1., //2 N/A
    1., //2 N/A
    1., //3 N/A
    1., //3 N/A
    1., //4 N/A
    1., //4 N/A
    1., //5 N/A
    1., //5 N/A
    1., //6 N/A
    1., //6 N/A
    1., //7 N/A
    1., //7 N/A
};


// need some SRanger io-controls 
// HAS TO BE IDENTICAL TO THE DRIVER's FILE!
// so far the same for mk2 and mk3
#include "sranger_mk23_ioctl.h"

// SRanger data exchange structs and consts
#include "MK2_FB_spm_dataexchange.h" 
#include "MK3_FB_spm_dataexchange.h" 

#define MK2__FB_SPM_MAGIC_ADR  0x5000    /**< Magic struct is at this fixed addess in external SRAM */
#define MK3__FB_SPM_MAGIC_ADR  0x10F13F00 /**< Magic struct is at this fixed addess in external SRAM */

#define MK2__FB_SPM_MAGIC     0xEE01
#define MK3__FB_SPM_MAGIC     0x3202EE01

#define MK2_SDRAM_BUFFER 0x8000  // MK2 SDRAM START: word-adr 0x08000


// enable debug:
#define	SRANGER_DEBUG(S) 
#define	SRANGER_ERROR(S) 

#define CONST_DSP_F16 65536.
// #define VOLT2AIC(U)   (int)(gapp->xsm->Inst->VoltOut2Dig (gapp->xsm->Inst->BiasV2V (U)))

#define SR_HWI_TARGET_NONE 0
#define SR_HWI_TARGET_C54  1
#define SR_HWI_TARGET_C55  2

#if 0
#define CONV_16(X) X = int_2_sranger_int (X)
#define CONV_32(X) X = long_2_sranger_long (X)
#else
#define CONV_16(X) 
#define CONV_32(X) 
#endif

enum PLL_GROUP { PLL_SYMBOLS=1,
		 PLL_SINE=2,
		 PLL_TAUPAC=4,
		 PLL_OPERATION=0x20,
		 PLL_READINGS=0x40,
		 PLL_CONTROLLER_PHASE=0x100,
		 PLL_CONTROLLER_PHASE_AUTO=0x200,
		 PLL_CONTROLLER_PHASE_AUTO_SET=0x300,
		 PLL_CONTROLLER_AMPLITUDE=0x1000,
		 PLL_CONTROLLER_AMPLITUDE_AUTO=0x2000,
		 PLL_CONTROLLER_AMPLITUDE_AUTO_SET=0x3000,
		 PLL_ALL=0xffffff,
		 PLL_NONE=0
};


typedef struct{
    double  FSineHz;

    double 	Tau_PAC;
    double  deltaReT;
    double  deltaImT;

    double  PI_Phase_Out;
    double  volumeSine;
    gint32  ctrlmode_Phase;
    double  setpoint_Phase;
    double  corrmax_Phase;
    double  corrmin_Phase;
    double  memI_Phase;
    double  icoef_Phase;
    double  pcoef_Phase;
    double  errorPI_Phase;
    double  signum_ci_Phase, ci_gain_Phase;
    double  signum_cp_Phase, cp_gain_Phase;
    double  auto_set_BW_Phase;

    gint32  ctrlmode_Amp;
    double  setpoint_Amp;
    double  corrmax_Amp;
    double  corrmin_Amp;
    double  memI_Amp;
    double  icoef_Amp;
    double  pcoef_Amp;
    double  errorPI_Amp;
    double  signum_ci_Amp, ci_gain_Amp;
    double  signum_cp_Amp, cp_gain_Amp;
    double  auto_set_BW_Amp;

    double  Qfactor;
    double  GainRes;

    gint32  LPSelect_Phase;
    gint32  LPSelect_Amp;

    double  Reference[4];
    double  Range[4];
    double  ClipMin[4];
    double  ClipMax[4];

// life watches
    double  InputFiltered;
    double  SineOut0;
    double  phase;
    double  amp_estimation;
#define F64_Excitation 0
#define F64_ResPhaseLP 1
#define F64_ResAmpLP   2
#define F64_ExecAmpLP  3
    double  Filter64Out[4]; // [0] : excitation, [1] : ResPhaseLP, [2] : ResAmpLP, [3] ExecAmpLP

// #define MAX_PAC_BLCKLEN 999999
#define PAC_BLCKLEN 1000000
    gint32  blcklen;
    double  *Signal1; // -- from PSignal1 pointed block on DSP
    double  *Signal1x; // -- from PSignal1 pointed block on DSP
    double  *Signal2; // -- from PSignal1 pointed block on DSP
    double  *Signal2x; // -- from PSignal1 pointed block on DSP
    gint32  *tmp_array;
    double  *x_array;
    double  *x_array_x;

    double  tune_freq[3]; // start, stop, step
    double  tune_integration_time;

} PAC_control;


/*
 * general hardware abstraction class for Signal Ranger compatible hardware
 * - instrument independent device support part
 * =================================================================
 */


// SRanger type DSP common HwI device abstraction level
class sranger_common_hwi_dev{

public: 

    sranger_common_hwi_dev() { sranger_mark_id = -2; }; // pure virtual
    virtual ~sranger_common_hwi_dev() {};

    virtual int read_pll_symbols (){ return -1; };
    virtual void read_pll_array32 (gint64 address, int n, gint32 *arr){};
    virtual void write_pll_array32 (gint32 address, int n, gint32 *arr){};
    virtual int read_pll (PAC_control &pll, PLL_GROUP group){ return -1; };
    virtual int read_pll_signal1 (PAC_control &pll, int n, double scale=1., gint flag=FALSE){ return 0; };
    virtual int read_pll_signal2 (PAC_control &pll, int n, double scale=1., gint flag=FALSE){ return 0; };
    virtual int write_pll (PAC_control &pll, PLL_GROUP group){ return -1; };
    virtual void set_blcklen (int len){};
    virtual void set_scope (int s1, int s2){};
    virtual void setup_step_response (double dPhase, double dAmplitude){};

    virtual gchar* get_info() { return NULL; };


    // ========================================
    
    int get_mark_id () { return sranger_mark_id; };
    
protected:
    int sranger_mark_id;
};

// MK2 translation interface 
class sranger_mk2_hwi_dev : public sranger_common_hwi_dev{

public: 
    sranger_mk2_hwi_dev(){
	SRANGER_DEBUG("open driver");
	g_print ("HWI-DEV-MK2-I** HwI SR-MK2 probing\n");
	productid = g_strdup ("not yet identified");
	swap_flg = 0;
	magic_data.magic = 0; // set to zero, this means all data is invalid!
	target = SR_HWI_TARGET_NONE;
	sranger_mark_id = -1;

	dsp=0;

	if((dsp = open (sr_device, O_RDWR)) <= 0){
		g_print ("HWI-DEV-MK2-E01-- can not open device >%s<, please check permissions. \n",
			 sr_device);
		SRANGER_ERROR(
			"Can´t open <" << sr_device << ">, reason: " << strerror(errno) << std::endl
			<< "please make sure:" << std::endl
			<< "-> that the device exists and has proper access rights" << std::endl
			<< "-> that the kernel module loaded" << std::endl
			<< "-> the USB connection to SignalRanger" << std::endl
			<< "-> that the SR-MK2/3 is powered on");
		productid=g_strdup_printf ("Device used: %s\n\n"
					   "Make sure:\n"
					   "-> that the device exists and has proper access rights\n"
					   "-> that the kernel module loaded (try 'dmesg')\n"
					   "-> the USB connection to SignalRanger is OK\n"
					   "-> that the SR-MK2/3 is powered on\n"
					   "Start 'gxsm2 -h no' to change the device path/name.",
					   sr_device);
//		gapp->alert (N_("No Hardware"), N_("Open Device failed."), productid, 1);
		dsp = 0;
		return;
	}
	else{
		int ret;
		unsigned int vendor, product;
		if ((ret=ioctl(dsp, SRANGER_MK2_IOCTL_VENDOR, (unsigned long)&vendor)) < 0){
			SRANGER_ERROR(strerror(ret) << " cannot query VENDOR" << std::endl
				      << "Device: " << sr_device);
			g_free (productid);
			productid=g_strdup_printf ("Device used: %s\n Start 'gxsm2 -h no' to correct the problem.", sr_device);
//			gapp->alert (N_("Unkonwn Hardware"), N_("Query Vendor ID failed."), productid, 1);
			g_print ("HWI-DEV-MK2-E02-- unkown hardware, vendor ID mismatch.\n");
			close (dsp);
			dsp = 0;
			return;
		}
		if ((ret=ioctl(dsp, SRANGER_MK2_IOCTL_PRODUCT, (unsigned long)&product)) < 0){
			SRANGER_ERROR(strerror(ret) << " cannot query PRODUCT" << std::endl
				      << "Device: " << sr_device);
			g_free (productid);
			productid=g_strdup_printf ("Device used: %s\n Start 'gxsm2 -h no' to correct the problem.", sr_device);
//			gapp->alert (N_("Unkonwn Hardware"), N_("Query Product ID failed."), productid, 1);
			g_print ("HWI-DEV-MK2-E03-- unkown hardware, product ID mismatch.\n");
			close (dsp);
			dsp = 0;
			return;
		}
		if (vendor == 0x0a59 || vendor == 0x1612){
			g_free (productid);
			if (vendor == 0x0a59 && product == 0x0101){
				productid=g_strdup ("Vendor/Product: B.Paillard, Signal Ranger STD");
//				gapp->alert (N_("Wrong Hardware detected"), N_("No MK2 found."), productid, 1);
				g_print ("HWI-DEV-MK2-E04-- wrong hardware: SR-STD, please use SR-SP2/STD HwI.\n");
				target = SR_HWI_TARGET_C54;
				close (dsp);
				dsp=0;
				exit (-1);
				return;
			}
			else if (vendor == 0x0a59 && product == 0x0103){
				productid=g_strdup ("Vendor/Product: B.Paillard, Signal Ranger SP2");
//				gapp->alert (N_("Wrong Hardware detected"), N_("No MK2 found."), productid, 1);
				g_print ("HWI-DEV-MK2-E05-- wrong hardware: SR-SP2, please use SR-SP2/STD HwI.\n");
				target = SR_HWI_TARGET_C54;
				close (dsp);
				dsp=0;
				exit (-1);
				return;
			}else if (vendor == 0x1612 && product == 0x0100){
				productid=g_strdup ("Vendor/Product: B.Paillard, Signal Ranger MK2 (1612:0100)");
				g_print ("HWI-DEV-MK2-I01-- SR-MK2 1612:0100 found.\n");
				target = SR_HWI_TARGET_C55;
				sranger_mark_id = 2;
			}else if (vendor == 0x1612 && product == 0x0101){
				productid=g_strdup ("Vendor/Product: B.Paillard, Signal Ranger MK2-NG (1612:0101)");
				g_print ("HWI-DEV-MK2-I02-- SR-MK2-NG 1612:0101 found.\n");
				target = SR_HWI_TARGET_C55;
				sranger_mark_id = 2;
			}else if (vendor == 0x1612 && product == 0x0103){
				productid=g_strdup ("Vendor/Product: B.Paillard, Signal Ranger MK3 (1612:0103)");
				g_print ("HWI-DEV-MK2-I03-- SR-MK3-NG 1612:0103 found -- reassigning...\n");
				target = SR_HWI_TARGET_C55;
				sranger_mark_id = 3;
				close (dsp);
				dsp=0;
				return;
			}else{
				productid=g_strdup ("Vendor/Product: B.Paillard, unkown version!");
//				gapp->alert (N_("Unkonwn Hardware detected"), N_("No Signal Ranger found."), productid, 1);
				g_print ("HWI-DEV-MK2-E06-- SR-MK?? 1612:%s found -- not supported.\n", productid);
				close (dsp);
				dsp=0;
				return;
			}
				
			g_print ("HWI-DEV-MK2-I** reading DSP magic informations and code version.\n");
			// now read magic struct data
			lseek (dsp, MK2__FB_SPM_MAGIC_ADR, SRANGER_MK23_SEEK_DATA_SPACE | SRANGER_MK23_SEEK_ATOMIC);
			sr_read (dsp, &magic_data, sizeof (magic_data)); 
			swap_flg = 0;
			g_print ("HWI-DEV-MK2-I*CPU* DSP-MAGIC  : %04x   [%04x]\n", magic_data.magic, MK2__FB_SPM_MAGIC);
			if (magic_data.magic != MK2__FB_SPM_MAGIC){
				g_print ("HWI-DEV-MK2-I** checking for swap match.\n");
				swap (&magic_data.magic);
				g_print ("HWI-DEV-MK2-I*BIG* DSP-MAGIC  : %04x   [%04x]\n", magic_data.magic, MK2__FB_SPM_MAGIC);
				if (magic_data.magic != MK2__FB_SPM_MAGIC){

					std::cout << "Wrong DSP magic, checking for old DSP magic location..." << std::endl;
					g_print ("HWI-DEV-MK2-ME01-- wrong magic/location/version.\n");
					// Test for old DSP code at 0x4000 now read magic struct data
					lseek (dsp, 0x4000, SRANGER_MK23_SEEK_DATA_SPACE | SRANGER_MK23_SEEK_ATOMIC);
					sr_read (dsp, &magic_data, sizeof (magic_data)); 
					swap_flg = 0;
					if (magic_data.magic != MK2__FB_SPM_MAGIC){
						swap (&magic_data.magic);
						if (magic_data.magic == MK2__FB_SPM_MAGIC){
							std::cout << "WARNING: Found old DSP code and magic (SWAP) and layout please update DSP code!" << std::endl;
							g_print ("HWI-DEV-MK2-I** swap match OK.\n");
							goto old_magic_swap;
						}
					} else {
						std::cout << "WARNING: Found old DSP code and magic and layout please update DSP code!" << std::endl;
						g_print ("HWI-DEV-MK2-I** non swap match OK (running PPC host platform?).\n");
						goto old_magic;
					}

					SRANGER_ERROR ("DSP SPM soft cannot be identified: Magic unkown");
					productid=g_strdup_printf ("Bad Magic: %04x\n"
								   "Please launch the correct DSP software before restarting GXSM.",
								   magic_data.magic);
//					gapp->alert (N_("Wrong DSP magic"), N_("DSP software was not identified."), productid, 1);
					std::cout << "Wrong DSP magic: DSP SPM software was not identified." << productid << std::endl;
					std::cout << 
						"* Please Load/Flash the correct SPM code into the MK2-A810 and try again.\n"
						"* If you need to start GXSM temporary without hardware for adjusting\n"
						"* preferences or daya analysis only, use this command:\n"
						"* $ gxsm -h no\n"
						"----------------------------------------------------- exiting now."
						  << std::endl;
					g_print ("HWI-DEV-MK2-E08-- magic match faild.\n");
					close (dsp);
					dsp=0;
					magic_data.magic = 0; // set to zero, this means all data is invalid!
					exit (-1);
					return;
				}
			old_magic_swap:
				g_print ("HWI-DEV-MK2-ME02-- old magic swap.\n");
				// no swapp all to fix endianess
				swap_flg = 1;
				swap (&magic_data.version);
				swap (&magic_data.year);
				swap (&magic_data.mmdd);
				swap (&magic_data.dsp_soft_id);
				swap (&magic_data.statemachine);
				swap (&magic_data.AIC_in);
				swap (&magic_data.AIC_out);
				swap (&magic_data.AIC_reg);
				swap (&magic_data.feedback);
				swap (&magic_data.analog);
				swap (&magic_data.scan);
				swap (&magic_data.move);
				swap (&magic_data.probe);
				swap (&magic_data.autoapproach);
				swap (&magic_data.datafifo);
				swap (&magic_data.probedatafifo);
				swap (&magic_data.scan_event_trigger);
				swap (&magic_data.feedback_mixer);
				swap (&magic_data.CR_out_puls);
				swap (&magic_data.external);
				swap (&magic_data.CR_generic_io);
				swap (&magic_data.recorder);
			}
			
		old_magic:
			SRANGER_DEBUG ("SRanger, FB_SPM soft: Magic data OK");
			g_print ("HWI-DEV-MK2-I**-- magic data OK.\n");

		 	g_print ("HWI-DEV-MK2-I*CPU* DSP-SoftId : %04x   [HwI:%04x]\n", magic_data.dsp_soft_id, FB_SPM_SOFT_ID);
#if 0
			if (FB_SPM_SOFT_ID != magic_data.dsp_soft_id){
				gchar *details = g_strdup_printf(
					"Bad SR DSP Software ID %4X found.\n"
					"SR DSP Software ID %4X expected.\n"
					"This non SPM DSP code will not work for GSXM, cannot proceed."
					"Please launch the correct DSP software before restarting GXSM.",
					(unsigned int) magic_data.dsp_soft_id,
					(unsigned int) FB_SPM_SOFT_ID);
				SRANGER_DEBUG ("Signal Ranger FB_SPM soft Version mismatch\n" << details);
//				gapp->alert (N_("Warning"), N_("Signal Ranger FB_SPM software version mismatch detected!"), details, 1);
				g_print ("HWI-DEV-MK2-VE01-- old magic -- DSP software version mismatch.\n");
				g_free (details);
				close (dsp);
				dsp=0;
				magic_data.magic = 0; // set to zero, this means all data is invalid!
				exit (-1);
				return;
			}
				
			g_print ("HWI-DEV-MK2-I*CPU* DSP-Version: %04x   [HwI:%04x]\n", magic_data.version, FB_SPM_VERSION);
			if (FB_SPM_VERSION != magic_data.version || 
			    FB_SPM_SOFT_ID != magic_data.dsp_soft_id){
				gchar *details = g_strdup_printf(
					"Detected SRanger DSP Software Version: %x.%02x\n"
					"GXSM was build for DSP Software Version: %x.%02x\n\n"
					"Note: This may cause incompatility problems and unpredictable toubles,\n"
					"however, trying to proceed in case you know what you are doing.\n\n"
					"SwapFlag: %d   Target: %d\n",
					magic_data.version >> 8, 
					magic_data.version & 0xff,
					FB_SPM_VERSION >> 8, 
					FB_SPM_VERSION & 0xff,
					swap_flg, target)
				SRANGER_DEBUG ("Signal Ranger FB_SPM soft Version mismatch\n" << details);
				g_print ("HWI-DEV-MK2-VW01-- DSP software version mismatch warning.\n%s\n", details);
//				gapp->alert (N_("Warning"), N_("Signal Ranger FB_SPM software version mismatch detected!"), details, 1);
				g_free (details);
			}
#endif
				
			SRANGER_DEBUG ("ProductId:" << productid);
		}else{
			SRANGER_ERROR ("unkown vendor, exiting");
			g_print ("HWI-DEV-MK2-E07-- Unkown Device Vendor ID.\n");
			close (dsp);
			dsp = 0;
			return;
		}
	}
	g_print ("***MK2 magic.feedback= 0x%06x mixer= 0x%06x scan= 0x%06x\n", magic_data.feedback, magic_data.feedback_mixer, magic_data.scan);
}

    ~sranger_mk2_hwi_dev(){
	SRANGER_DEBUG ("closing connection to SRanger driver");
	g_print ("HWI-DEV-MK2-BYBY -- closing all DSP links.\n");
	if (dsp) close (dsp);
	if (productid) g_free (productid);
    }

// data translation helpers

    void swap (guint16 *addr){
	guint16 temp1, temp2;
	temp1 = temp2 = *addr;
	*addr = ((temp2 & 0xFF) << 8) | ((temp1 >> 8) & 0xFF);
    }

    void swap (gint16 *addr){
	guint16 temp1, temp2;
	temp1 = temp2 = *addr;
	*addr = ((temp2 & 0xFF) << 8) | ((temp1 >> 8) & 0xFF);
    }

    void swap (gint32 *addr){
	gint32 temp1, temp2, temp3, temp4;

	temp1 = (*addr)       & 0xFF;
	temp2 = (*addr >> 8)  & 0xFF;
	temp3 = (*addr >> 16) & 0xFF;
	temp4 = (*addr >> 24) & 0xFF;


	if (target == SR_HWI_TARGET_C55)
		*addr = (temp3 << 24) | (temp4 << 16) | (temp1 << 8) | temp2;
	else // can assume so far else is: if (target == SR_HWI_TARGET_C54)
		*addr = (temp1 << 24) | (temp2 << 16) | (temp3 << 8) | temp4;
    }

/*
Qm.n  (m+n+1)bits total, n=fractional bits, n=0: integer

Float to Q
To convert a number from floating point to Qm.n format:
Multiply the floating point number by 2^n
Round to the nearest integer

Q to Float
To convert a number from Qm.n format to floating point:
Convert the number to floating point as if it were an integer
Multiply by 2^(-n)
*/

// 1<<15 = 32768    stay away 1 from limits to avoid troubles!
    gint32 float_2_sranger_q15 (double x){
	if (x >= 1.)
		return 32767;
	if (x <= -1.)
		return -32766;
	
	return (gint32)round(x*32767.);
    }

// 1<<31 = 2147483648
    gint32 float_2_sranger_q31 (double x){
	if (x >= 1.)
		return 0x7FFFFFFF;
	if (x <= -1.)
		return -0x7FFFFFFE;
	
	return (gint32)round(x*2147483647.);
    }

    gint32 int_2_sranger_int (gint32 x){
	gint16 tmp = x > 32767 ? 32767 : x < -32766 ? -32766 : x; // saturate
	if (swap_flg)
		swap (&tmp);
	return (gint32)tmp;
    }

    guint16 uint_2_sranger_uint (guint16 x){
	guint16 tmp = x;
	if (swap_flg)
		swap (&tmp);
	return tmp;
    }

    gint32 long_2_sranger_long (gint32 x){
	if (swap_flg){
		swap (&x);
		return x;
	}

	if (target == SR_HWI_TARGET_C55){
		gint32 temp0, temp1, temp2, temp3;
		gchar  x32[4];
		
		
		temp0 = (x)       & 0xFF;
		temp1 = (x >> 8)  & 0xFF;
		temp2 = (x >> 16) & 0xFF;
		temp3 = (x >> 24) & 0xFF;

		x32[0] = temp2;
		x32[1] = temp3;
		x32[2] = temp0;
		x32[3] = temp1;

		x = *((gint32*)x32);
		
		return x;
	} else
		return x;
    }

    gint32 swap_32 (gint32 x){
	gint32 temp0, temp1, temp2, temp3;
	gchar  x32[4];
	temp0 = (x)       & 0xFF;
	temp1 = (x >> 8)  & 0xFF;
	temp2 = (x >> 16) & 0xFF;
	temp3 = (x >> 24) & 0xFF;
	
	x32[0] = temp2;
	x32[1] = temp3;
	x32[2] = temp0;
	x32[3] = temp1;
	
	x = *((gint32*)x32);
	
	return x;
    }

// SRanger format conversions and endianess adaptions
	void check_and_swap (gint16 &data) {
		if (swap_flg)
			swap (&data);
	};
	void check_and_swap (guint16 &data) {
		if (swap_flg)
			swap (&data);
	};
	void check_and_swap (gint32 &data) {
		if (swap_flg){
			swap (&data);
			return;
		}

		if (target == SR_HWI_TARGET_C55){
			gint32 x, temp0, temp1, temp2, temp3;
			gchar  x32[4];
		
			x = data;
			temp0 = (x)       & 0xFF;
			temp1 = (x >> 8)  & 0xFF;
			temp2 = (x >> 16) & 0xFF;
			temp3 = (x >> 24) & 0xFF;

			x32[0] = temp2;
			x32[1] = temp3;
			x32[2] = temp0;
			x32[3] = temp1;

			data = *((gint32*)x32);
		}
	};

	inline void sr_read (int fh, void *d, size_t n){
		ssize_t ret;
		if ((ret = read (fh, d, n)) < 0){
			gchar *details = g_strdup_printf ("ret=%d", (int)ret);
//			gapp->alert (N_("DSP read error"), N_("Error reading data from DSP."), details, 1);
			g_free (details);
		}
	};
	inline void sr_write (int fh, const void *d, size_t n){
		ssize_t ret;
		if ((ret = write (fh, d, n)) < 0){
			gchar *details = g_strdup_printf ("ret=%d",(int)ret);
//			gapp->alert (N_("DSP read error"), N_("Error reading data from DSP."), details, 1);
			g_free (details);
		}
	};

    void read_pll_array32 (gint64 address, int n, gint32 *arr){
	gint64 nleft = n * sizeof (gint32);
	int i_block_start = 0;
	#define BL 32768
	for (gint64 a = address; nleft > 0; a += BL/2){
	    lseek (dsp, a, SRANGER_MK23_SEEK_DATA_SPACE);
	    sr_read (dsp, &arr[i_block_start], (size_t)(nleft > BL ? BL : nleft)); 
	    i_block_start += BL/4;
	    nleft -= BL;
	}
	for (int i=0; i<n; ++i) 
//	    CONV_32 (arr[i]);
	    arr[i] = swap_32 (arr[i]);

//	int i=0; g_print ("MK2 Signal1 arr[%d] = 0x%08x\n", i, arr[i]);
//	i=1; g_print ("MK2 Signal2 arr[%d] = 0x%08x\n", i, arr[i]);
//	i=998; g_print ("MK2 Signal1 arr[%d] = 0x%08x\n", i, arr[i]);
//	i=999; g_print ("MK2 Signal2 arr[%d] = 0x%08x\n", i, arr[i]);
    }
    

    void set_blcklen (int len){
	lseek (dsp, magic_data.recorder, SRANGER_MK23_SEEK_DATA_SPACE | SRANGER_MK23_SEEK_ATOMIC);
	dsp_recorder.blcklen32 = long_2_sranger_long (len);
//	dsp_recorder.blcklen32 = swap_32 (len);
	dsp_recorder.pflg = int_2_sranger_int (2);
	sr_write (dsp, &dsp_recorder, sizeof (dsp_recorder));
    }

    // needs set_blcklen to finish and write!
    void set_scope (int s1, int s2){
	if (s1 >= 0)
	    switch (s1){
	    case 8: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.feedback + 4); break; // cb_Ic
	    case 9: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.feedback + 24); break; // z32neg
	    case 10: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.feedback + 14); break; // I_iir
	    case 11: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.feedback + 20); break; // I_avg
	    case 12: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.feedback + 22); break; // I_rms
	    case 13: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.feedback_mixer + 20); break; // delta
	    case 14: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.scan + 48); break; // xyz_vec[0]
	    case 15: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.scan + 50); break; // xyz_vec[1]
	    case 16: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.scan + 52); break; // xyz_vec[2]
	    case 17: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.scan + 54); break; // xy_r_vec[0]
	    case 18: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.scan + 56); break; // xy_r_vec[1]
	    case 19: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_in + 0); break; // IN_0
	    case 20: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_out + 0); break; // OUT_0
	    case 21: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_in + 2); break; // IN_0
	    case 22: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_out + 2); break; // OUT_0
	    case 23: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_in + 4); break; // IN_0
	    case 24: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_out + 4); break; // OUT_0
	    case 25: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_in + 6); break; // IN_0
	    case 26: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_out + 6); break; // OUT_0
	    case 27: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_in + 8); break; // IN_0
	    case 28: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_out + 8); break; // OUT_0
	    case 29: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_in + 10); break; // IN_0
	    case 30: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_out + 10); break; // OUT_0
	    case 31: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_in + 12); break; // IN_0
	    case 32: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_out + 12); break; // OUT_0
	    case 33: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_in + 14); break; // IN_0
	    case 34: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.AIC_out + 14); break; // OUT_0
	    default: dsp_recorder.pSignal1 = long_2_sranger_long (magic_data.feedback + 14); break; // I_iir
	    }
	else
	    dsp_recorder.pSignal1 = long_2_sranger_long (-s1);

	if (s2 >= 0)
	    switch (s2){
	    case 8: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.feedback + 4); break; // cb_Ic
	    case 9: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.feedback + 24); break; // z32neg
	    case 10: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.feedback + 14); break; // I_iir
	    case 11: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.feedback + 20); break; // I_avg
	    case 12: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.feedback + 22); break; // I_rms
	    case 13: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.feedback_mixer + 20); break; // delta
	    case 14: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.scan + 48); break; // xyz_vec[0]
	    case 15: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.scan + 50); break; // xyz_vec[1]
	    case 16: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.scan + 52); break; // xyz_vec[2]
	    case 17: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.scan + 54); break; // xy_r_vec[0]
	    case 18: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.scan + 56); break; // xy_r_vec[1]
	    case 19: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_in + 0); break; // IN_0
	    case 20: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_out + 0); break; // OUT_0
	    case 21: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_in + 2); break; // IN_0
	    case 22: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_out + 2); break; // OUT_0
	    case 23: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_in + 4); break; // IN_0
	    case 24: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_out + 4); break; // OUT_0
	    case 25: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_in + 6); break; // IN_0
	    case 26: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_out + 6); break; // OUT_0
	    case 27: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_in + 8); break; // IN_0
	    case 28: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_out + 8); break; // OUT_0
	    case 29: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_in + 10); break; // IN_0
	    case 30: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_out + 10); break; // OUT_0
	    case 31: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_in + 12); break; // IN_0
	    case 32: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_out + 12); break; // OUT_0
	    case 33: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_in + 14); break; // IN_0
	    case 34: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.AIC_out + 14); break; // OUT_0
	    default: dsp_recorder.pSignal2 = long_2_sranger_long (magic_data.feedback + 24); break; // z32neg
	    }
	else
	    dsp_recorder.pSignal2 = long_2_sranger_long (-s2);

	dsp_recorder.blcklen16 = int_2_sranger_int (-1);
	dsp_recorder.blcklen32 = int_2_sranger_int (-1);
	dsp_recorder.pad  = int_2_sranger_int (0);
	dsp_recorder.pflg = int_2_sranger_int (0);
//	g_print ("MK2 magic.feedback= 0x%06x mixer= 0x%06x scan= 0x%06x\n", magic_data.feedback, magic_data.feedback_mixer, magic_data.scan);
//	g_print ("MK2rec selected: pS1= 0x%06x pS2= 0x%06x\n", 
//		 long_2_sranger_long (dsp_recorder.pSignal1),
//		 long_2_sranger_long (dsp_recorder.pSignal2)
//	    );
    }

    int read_pll_signal1 (PAC_control &pll, int n, double scale=1., gint flag=FALSE){
	lseek (dsp, magic_data.recorder, SRANGER_MK23_SEEK_DATA_SPACE | SRANGER_MK23_SEEK_ATOMIC);
	sr_read (dsp, &dsp_recorder, sizeof (dsp_recorder));
	pll.blcklen = long_2_sranger_long (dsp_recorder.blcklen32);

//	g_print ("MK2rec: pS1=%8x pS2=%8x n16=%d n32=%d p=%d\n", 
//		 long_2_sranger_long (dsp_recorder.pSignal1),
//		 long_2_sranger_long (dsp_recorder.pSignal2),
//		 long_2_sranger_long (dsp_recorder.blcklen16),
//		 long_2_sranger_long (dsp_recorder.blcklen32),
//		 int_2_sranger_int (dsp_recorder.pflg)
//	    );

	if (pll.blcklen == -1){
	    if (n > 0 && n <= PAC_BLCKLEN){
		read_pll_array32 (MK2_SDRAM_BUFFER, n<<1, pll.tmp_array);
		for (int i=0; i<n; ++i)
		    pll.Signal1[i] = (double)pll.tmp_array[i<<1] * scale;
	    }
	    if (flag)
		set_blcklen (n);
	    return 0;
	}
	return -1;
    }
    
    // must preceed a read of signal 1.
    int read_pll_signal2 (PAC_control &pll, int n, double scale=1., gint flag=FALSE){ 
	for (int i=0; i<n; ++i)
	    pll.Signal2[i] = (double)pll.tmp_array[(i<<1)+1] * scale;

	return 0; 
    };


protected:
    int dsp; // connection to SRanger
    SPM_MAGIC_DATA_LOCATIONS magic_data;
    int target;
    int swap_flg;

private:
    gchar *productid;

protected:
    RECORDER     dsp_recorder;
};





class sranger_mk3_hwi_dev : public sranger_common_hwi_dev{
public:
    sranger_mk3_hwi_dev(){
	SRANGER_DEBUG("open driver");
	g_print ("HWI-DEV-MK3-I** HwI SR-MK3 probing\n");
	productid = g_strdup ("not yet identified");
	swap_flg = 0;
	magic_data.magic = 0; // set to zero, this means all data is invalid!
	target = SR_HWI_TARGET_NONE;
	sranger_mark_id = -2;

	// just this as reference is set to NULL as indicatior all pll refs need to be read from DSP first.
	dsp_pll.volumeSine = 0;

	dsp=0;

	dsp = open (sr_device, O_RDWR);
	if(dsp <= 0){
	    g_print ("HWI-DEV-MK3-E01-- can not open device >%s<, please check permissions. \nError\n", 
		     SR_DEVICE);
	    SRANGER_ERROR(
		"Can´t open <" << SR_DEVICE << ">, reason: " << strerror(errno) << std::endl
		<< "please make sure:" << std::endl
		<< "-> that the device exists and has proper access rights" << std::endl
		<< "-> that the kernel module loaded" << std::endl
		<< "-> the USB connection to SignalRanger" << std::endl
		<< "-> that the SR-MK2/3 is powered on");
	    productid=g_strdup_printf ("Device used: %s\n\n"
				       "Make sure:\n"
				       "-> that the device exists and has proper access rights\n"
				       "-> that the kernel module loaded (try 'dmesg')\n"
				       "-> the USB connection to SignalRanger is OK\n"
				       "-> that the SR-MK2/3 is powered on\n"
				       "Start 'gxsm2 -h no' to change the device path/name.",
				       SR_DEVICE);
//		gapp->alert (N_("No Hardware"), N_("Open Device failed."), productid, 1);
	    dsp = 0;
	    exit (-1);
	    return;
	}
	else{
	    int ret;
	    unsigned int vendor, product;
	    if ((ret=ioctl(dsp, SRANGER_MK2_IOCTL_VENDOR, (unsigned long)&vendor)) < 0){
		SRANGER_ERROR(strerror(ret) << " cannot query VENDOR" << std::endl
			      << "Device: " << SR_DEVICE);
		g_free (productid);
		productid=g_strdup_printf ("Device used: %s\n Start 'gxsm2 -h no' to correct the problem.", SR_DEVICE);
//			gapp->alert (N_("Unkonwn Hardware"), N_("Query Vendor ID failed."), productid, 1);
		g_print ("HWI-DEV-MK3-E02-- unkown hardware, vendor ID mismatch.\n");
		close (dsp);
		dsp = 0;
		exit (-1);
		return;
	    }
	    if ((ret=ioctl(dsp, SRANGER_MK2_IOCTL_PRODUCT, (unsigned long)&product)) < 0){
		SRANGER_ERROR(strerror(ret) << " cannot query PRODUCT" << std::endl
			      << "Device: " << SR_DEVICE);
		g_free (productid);
		productid=g_strdup_printf ("Device used: %s\n Start 'gxsm2 -h no' to correct the problem.", SR_DEVICE);
//			gapp->alert (N_("Unkonwn Hardware"), N_("Query Product ID failed."), productid, 1);
		g_print ("HWI-DEV-MK3-E03-- unkown hardware, product ID mismatch.\n");
		close (dsp);
		dsp = 0;
		return;
	    }
	    if (vendor == 0x0a59 || vendor == 0x1612){
		g_free (productid);
		if (vendor == 0x0a59 && product == 0x0101){
		    productid=g_strdup ("Vendor/Product: B.Paillard, Signal Ranger STD");
//				gapp->alert (N_("Wrong Hardware detected"), N_("No MK2 found."), productid, 1);
		    g_print ("HWI-DEV-MK3-E04-- wrong hardware: SR-STD, please use SR-SP2/STD HwI.\n");
		    target = SR_HWI_TARGET_C54;
		    close (dsp);
		    dsp=0;
		    exit (-1);
		    return;
		}
		else if (vendor == 0x0a59 && product == 0x0103){
		    productid=g_strdup ("Vendor/Product: B.Paillard, Signal Ranger SP2");
//				gapp->alert (N_("Wrong Hardware detected"), N_("No MK2 found."), productid, 1);
		    g_print ("HWI-DEV-MK3-E05-- wrong hardware: SR-SP2, please use SR-SP2/STD HwI.\n");
		    target = SR_HWI_TARGET_C54;
		    close (dsp);
		    dsp=0;
		    exit (-1);
		    return;
		}else if (vendor == 0x1612 && product == 0x0100){
		    productid=g_strdup ("Vendor/Product: B.Paillard, Signal Ranger MK2 (1612:0100)");
		    g_print ("HWI-DEV-MK3-I01-- SR-MK2 1612:0100 found (autoprobe continue).\n");
		    target = SR_HWI_TARGET_C55;
		    close (dsp);
		    dsp=0;
		    return;
		}else if (vendor == 0x1612 && product == 0x0101){
		    productid=g_strdup ("Vendor/Product: B.Paillard, Signal Ranger MK2-NG (1612:0101)");
		    g_print ("HWI-DEV-MK3-I02-- SR-MK2-NG 1612:0101 found (autoprobe continue).\n");
		    target = SR_HWI_TARGET_C55;
		    close (dsp);
		    dsp=0;
		    return;
		}else if (vendor == 0x1612 && product == 0x0103){
		    productid=g_strdup ("Vendor/Product: B.Paillard, Signal Ranger MK3 (1612:0103)");
		    g_print ("HWI-DEV-MK3-I03-- SR-MK3-NG 1612:0103 found -- OK, taking it.\n");
		    target = SR_HWI_TARGET_C55;
		    sranger_mark_id = 3;
		}else{
		    productid=g_strdup ("Vendor/Product: B.Paillard, unkown version!");
//				gapp->alert (N_("Unkonwn Hardware detected"), N_("No Signal Ranger found."), productid, 1);
		    g_print ("HWI-DEV-MK3-E06-- SR-MK?? 1612:%s found -- not supported.\n", productid);
		    close (dsp);
		    dsp=0;
		    return;
		}
				
		g_print ("HWI-DEV-MK3-I** reading DSP magic informations and code version.\n");
		// now read magic struct data
		lseek (dsp, MK3__FB_SPM_MAGIC_ADR, SRANGER_MK23_SEEK_DATA_SPACE | SRANGER_MK23_SEEK_ATOMIC);
		sr_read (dsp, &magic_data, sizeof (magic_data)); 
		swap_flg = 0;
		g_print ("HWI-DEV-MK3-I*CPU* DSP-MAGIC  : %08x   [M:%08x]\n", magic_data.magic, MK3__FB_SPM_MAGIC);
		if (magic_data.magic != MK3__FB_SPM_MAGIC){
		    close (dsp);
		    dsp=0;
		    SRANGER_DEBUG ("Wrong Magic");
		    g_print ("HWI-DEV-MK3-I** weird endianess of host (PPC?) not support yet.\n");
		    return; //
		}
				
		g_print ("HWI-DEV-MK3-I*CPU* DSP-SoftId : %08x   [HwI:%08x]\n", magic_data.dsp_soft_id, FB_SPM_SOFT_ID);
		g_print ("HWI-DEV-MK3-I*CPU* DSP-Version: %08x   [HwI:%08x]\n", magic_data.version, FB_SPM_VERSION);
		if (FB_SPM_VERSION != magic_data.version || 
		    FB_SPM_SOFT_ID != magic_data.dsp_soft_id){
		    gchar *details = g_strdup_printf(
			"Detected SRanger DSP Software Version: %x.%02x\n"
			"GXSM was build for DSP Software Version: %x.%02x\n\n"
			"Note: This may cause incompatility problems and unpredictable toubles,\n"
			"however, trying to proceed in case you know what you are doing.\n\n"
			"SwapFlag: %d   Target: %d\n",
			magic_data.version >> 8, 
			magic_data.version & 0xff,
			FB_SPM_VERSION >> 8, 
			FB_SPM_VERSION & 0xff,
			swap_flg, target)
			SRANGER_DEBUG ("Signal Ranger FB_SPM soft Version mismatch\n" << details);
		    g_print ("HWI-DEV-MK3-VW01-- DSP software version mismatch warning.\n%s\n", details);
//				gapp->alert (N_("Warning"), N_("Signal Ranger FB_SPM software version mismatch detected!"), details, 1);
		    g_free (details);
		}
				
		SRANGER_DEBUG ("ProductId:" << productid);

		g_print ("Detected SRanger MK3, DSP Software Version: %x.%02x Date: %04x-%04x\n"
			 "SwapFlag: %d   Target: %d\n"
			 "Magic.feedback..: %08x\n"
			 "Magic.analog.... : %08x\n"
			 "Magic.scan...... : %08x\n",
			 magic_data.version >> 8, 
			 magic_data.version & 0xff,
			 magic_data.year, magic_data.mmdd, 
			 swap_flg, target,
			 magic_data.feedback,
			 magic_data.analog,
			 magic_data.scan
		    );

	    }else{
		SRANGER_ERROR ("unkown vendor, exiting");
		g_print ("HWI-DEV-MK3-E07-- Unkown Device Vendor ID.\n");
		close (dsp);
		dsp = 0;
		return;
	    }
	}
    }

/* Destructor
 * close device
 */
    ~sranger_mk3_hwi_dev(){
	SRANGER_DEBUG ("closing connection to SRanger driver");
	if (dsp) close (dsp);
	if (productid) g_free (productid);
    }


    inline void sr_read (int fh, void *d, size_t n, const gchar *dbg=NULL){
	ssize_t ret;
	if ((ret = read (fh, d, n)) < 0){
	    gchar *details = g_strdup_printf ("[N=%d], ret=%d, %s\nDbgInfo: %s", (int)n, (int)ret, strerror(ret), dbg?dbg:"NA");
//			gapp->alert (N_("DSP read error"), N_("Error reading data from DSP."), details, 1);
	    g_free (details);
	}
    };
    inline void sr_write (int fh, const void *d, size_t n, const gchar *dbg=NULL){
	ssize_t ret;
	if ((ret = write (fh, d, n)) < 0){
	    gchar *details = g_strdup_printf ("[N=%d], ret=%d, %s\nDbgInfo: %s",(int)n, (int)ret, strerror(ret), dbg?dbg:"NA");
//			gapp->alert (N_("DSP write error"), N_("Error writing data to DSP."), details, 1);
	    g_free (details);
	}
    };


// data translation helpers

    void swap (guint16 *addr){
	guint16 temp1, temp2;
	temp1 = temp2 = *addr;
	*addr = ((temp2 & 0xFF) << 8) | ((temp1 >> 8) & 0xFF);
    }

    void swap (gint16 *addr){
	guint16 temp1, temp2;
	temp1 = temp2 = *addr;
	*addr = ((temp2 & 0xFF) << 8) | ((temp1 >> 8) & 0xFF);
    }

    void swap (gint32 *addr){
	gint32 temp1, temp2, temp3, temp4;

	temp1 = (*addr)       & 0xFF;
	temp2 = (*addr >> 8)  & 0xFF;
	temp3 = (*addr >> 16) & 0xFF;
	temp4 = (*addr >> 24) & 0xFF;


	if (target == SR_HWI_TARGET_C55)
	    *addr = (temp3 << 24) | (temp4 << 16) | (temp1 << 8) | temp2;
	else // can assume so far else is: if (target == SR_HWI_TARGET_C54)
	    *addr = (temp1 << 24) | (temp2 << 16) | (temp3 << 8) | temp4;
    }

    gint32 float_2_sranger_q15 (double x){
	if (x >= 1.)
	    return 32767;
	if (x <= -1.)
	    return -32766;
	
	return (gint32)(x*32767.);
    }

// 1<<31 = 2147483648
    gint32 float_2_sranger_q31 (double x){
	if (x >= 1.)
	    return 0x7FFFFFFF;
	if (x <= -1.)
	    return -0x7FFFFFFE;
	
	return (gint32)round(x*2147483647.);
    }

    gint32 int_2_sranger_int (gint32 x){
	gint16 tmp = x > 32767 ? 32767 : x < -32766 ? -32766 : x; // saturate
#if 0
	if (swap_flg)
	    swap (&tmp);
#endif
	return (gint32)tmp;
    }

    gint32 long_2_sranger_long (gint32 x){
#if 0
	if (swap_flg){
	    swap (&x);
	    return x;
	}

	if (target == SR_HWI_TARGET_C55){
	    gint32 temp0, temp1, temp2, temp3;
	    gchar  x32[4];
		
		
	    temp0 = (x)       & 0xFF;
	    temp1 = (x >> 8)  & 0xFF;
	    temp2 = (x >> 16) & 0xFF;
	    temp3 = (x >> 24) & 0xFF;

	    x32[0] = temp2;
	    x32[1] = temp3;
	    x32[2] = temp0;
	    x32[3] = temp1;

	    x = *((gint32*)x32);
		
	    return x;
	} else
	    return x;
#else
	return x;
#endif
    }


    int read_pll_symbols (){

	g_print ("sranger_mk3_hwi_dev::read_pll_symbols\n");
	lseek (dsp, magic_data.PLL_lookup, SRANGER_MK23_SEEK_DATA_SPACE | SRANGER_MK23_SEEK_ATOMIC);
	sr_read (dsp, &dsp_pll, sizeof (dsp_pll)); 

	
// **** THESE ARE ONLY ADRESSES FOR ACCESS!!! NOT THE DATA ITSELF ******
	CONV_32 (dsp_pll.pSignal1);
	CONV_32 (dsp_pll.pSignal2);
	CONV_32 (dsp_pll.Signal1);
	CONV_32 (dsp_pll.Signal2);

// Block length
	CONV_32 (dsp_pll.blcklen); // Max MaxSizeSigBuf-1 
	
// Sine variables
	CONV_32 (dsp_pll.deltaReT); 
	CONV_32 (dsp_pll.deltaImT); 
	CONV_32 (dsp_pll.volumeSine); 
 
// Phase/Amp detector time constant 
	CONV_32 (dsp_pll.Tau_PAC);

// Phase corrector variables
	CONV_32 (dsp_pll.PI_Phase_Out); 
	CONV_32 (dsp_pll.pcoef_Phase); 
	CONV_32 (dsp_pll.icoef_Phase); 
	CONV_32 (dsp_pll.errorPI_Phase); 
	CONV_32 (dsp_pll.memI_Phase); 
	CONV_32 (dsp_pll.setpoint_Phase); 
	CONV_32 (dsp_pll.ctrlmode_Phase); 
	CONV_32 (dsp_pll.corrmin_Phase); 
	CONV_32 (dsp_pll.corrmax_Phase); 
	
// Min/Max for the output signals
	CONV_32 (dsp_pll.ClipMin); 
	CONV_32 (dsp_pll.ClipMax); 

// Amp corrector variables
	CONV_32 (dsp_pll.ctrlmode_Amp);
	CONV_32 (dsp_pll.corrmin_Amp); 
	CONV_32 (dsp_pll.corrmax_Amp); 
        CONV_32 (dsp_pll.setpoint_Amp);
	CONV_32 (dsp_pll.pcoef_Amp); 
	CONV_32 (dsp_pll.icoef_Amp); 
	CONV_32 (dsp_pll.errorPI_Amp); 
	CONV_32 (dsp_pll.memI_Amp);
	
// LP filter selections
	CONV_32 (dsp_pll.LPSelect_Phase);
	CONV_32 (dsp_pll.LPSelect_Amp); 

// pointers to live signals
	CONV_32 (InputFiltered);       // Resonator Output Signal
	CONV_32 (SineOut0);            // Excitation Signal
	CONV_32 (phase);               // Resonator Phase (no LP filter)
	CONV_32 (PI_Phase_OutMonitor); // Excitation Freq. (no LP filter)
	CONV_32 (amp_estimation);      // Resonator Amp. (no LP filter)
	CONV_32 (volumeSineMonitor);   // Excitation Amp. (no LP filter) (same as volumeSine)
	CONV_32 (Filter64OutEFreq);    // Excitation Freq. (with LP filter) + 0
	CONV_32 (Filter64OutRPhase);   // Resonator Phase (with LP filter) + 4
	CONV_32 (Filter64OutRAmp);     // Resonator Amp. (with LP filter) + 8
	CONV_32 (Filter64OutEAmp);     // Excitation Amp. (with LP filter) + 12

	return 0;
    } // returns 0 if PLL capability available, else -1

// #define PAC_DEBUGL0_PRINT(format,args...) { g_print(format,##args); }
#define PAC_DEBUGL0_PRINT(format,args...) {;}

//#define PAC_DEBUGLR_PRINT(format,args...) { g_print(format,##args); }
#define PAC_DEBUGLR_PRINT(format,args...) {;}

#define PAC_DEBUGL1_PRINT(format,args...) { g_print(format,##args); }
//#define PAC_DEBUGL1_PRINT(format,args...) {;}

#define PAC_DEBUGL2_PRINT(format,args...) { g_print(format,##args); }
//#define PAC_DEBUGL2_PRINT(format,args...) {;}

    double read_pll_variable32 (gint64 address){
	gint32 x;
	lseek (dsp, address, SRANGER_MK23_SEEK_DATA_SPACE | SRANGER_MK23_SEEK_ATOMIC);
	sr_read (dsp, &x, sizeof (x)); 
	CONV_32 (x);
	PAC_DEBUGL0_PRINT ("sranger_mk3_hwi_dev::read_variable32[0x%06x] = %d\n", address, x);
	return (double)x;
    }

    gint32 read_pll_variable32i (gint64 address){
	gint32 x;
	lseek (dsp, address, SRANGER_MK23_SEEK_DATA_SPACE | SRANGER_MK23_SEEK_ATOMIC);
	sr_read (dsp, &x, sizeof (x)); 
	CONV_32 (x);
	PAC_DEBUGL0_PRINT ("sranger_mk3_hwi_dev::read_variable32[0x%06x] = %d\n", address, x);
	return x;
    }

    void write_pll_variable32 (gint64 address, double val){
	gint32 x = (gint32)val;
	PAC_DEBUGL0_PRINT ("sranger_mk3_hwi_dev::write_variable32[0x%06x] = %d\n", address, x);
	CONV_32 (x);
	lseek (dsp, address, SRANGER_MK23_SEEK_DATA_SPACE | SRANGER_MK23_SEEK_ATOMIC);
	sr_write (dsp, &x, sizeof (x)); 
    }

    void write_pll_variable32 (gint64 address, gint32 val){
	gint32 x = val;
	PAC_DEBUGL0_PRINT ("sranger_mk3_hwi_dev::write_variable32i[0x%06x] = %d %x\n", address, x, x);
	CONV_32 (x);
	lseek (dsp, address, SRANGER_MK23_SEEK_DATA_SPACE | SRANGER_MK23_SEEK_ATOMIC);
	sr_write (dsp, &x, sizeof (x)); 
    }

// 64bit writes must be atomic!!!

    double read_pll_variable64 (gint64 address){
	union { gint32 a,b; gint64 x; } v64;
//	if (ioctl(dsp, SRANGER_MK3_IOCTL_NON_ATOMIC_TRANSFER, 0) < 0){
//		PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::write_pll_variable64:  ERROR SWITCHING MK3 TO ATOMIC TRANSFER.\n");
//		return 0.;
//	}
	lseek (dsp, address, SRANGER_MK23_SEEK_DATA_SPACE | SRANGER_MK23_SEEK_ATOMIC);
	sr_read (dsp, &v64.x, sizeof (v64.x)); 
//	if ((ioctl(dsp, SRANGER_MK3_IOCTL_ATOMIC_TRANSFER, 0)) < 0){
//		PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::write_pll_variable64:  ERROR SWITCHING MK3 BACK TO NON-ATOMIC TRANSFER.\n");
//	}
	CONV_32 (v64.a);
	CONV_32 (v64.b);
	return (double)v64.x;
    }

    void write_pll_variable64 (gint64 address, gint64 val){
	union { gint32 a,b; gint64 x; } v64;
	v64.x = val;
	CONV_32 (v64.a);
	CONV_32 (v64.b);	
//	if (ioctl(dsp, SRANGER_MK3_IOCTL_NON_ATOMIC_TRANSFER, 0) < 0){
//		PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::write_pll_variable64:  ERROR SWITCHING MK3 TO ATOMIC TRANSFER.\n");
//		return;
//	}
	lseek (dsp, address, SRANGER_MK23_SEEK_DATA_SPACE | SRANGER_MK23_SEEK_ATOMIC);
	sr_write (dsp, &v64.x, sizeof (v64.x)); 
//	if ((ioctl(dsp, SRANGER_MK3_IOCTL_ATOMIC_TRANSFER, 0)) < 0){
//		PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::write_pll_variable64:  ERROR SWITCHING MK3 BACK TO NON-ATOMIC TRANSFER.\n");
//		return;
//	}
    }

    void write_pll_variable64 (gint64 address, double val){
	write_pll_variable64 (address, (gint64)val);
    }

    void read_pll_array32 (gint64 address, int n, gint32 *arr){
	gint64 nleft = n * sizeof (gint32);
	int i_block_start = 0;
	for (gint64 a = address; nleft > 0; a += 32764){
	    lseek (dsp, a, SRANGER_MK23_SEEK_DATA_SPACE);
	    sr_read (dsp, &arr[i_block_start], (size_t)(nleft > 32764 ? 32764 : nleft)); 
	    i_block_start += 8191; // =32764/4
	    nleft -= 32764;
	}
	for (int i=0; i<n; ++i) 
	    CONV_32 (arr[i]);
    }

    void write_pll_array32 (gint64 address, int n, gint32 *arr){
	for (int i=0; i<n; ++i) 
	    CONV_32 (arr[i]);
	lseek (dsp, address, SRANGER_MK23_SEEK_DATA_SPACE);
	sr_write (dsp, arr, n * sizeof (gint32)); 
	for (int i=0; i<n; ++i) 
	    CONV_32 (arr[i]);
    }

    int read_pll (PAC_control &pll, PLL_GROUP group){
	// make sure we got tht symbols read
	if (group & PLL_SYMBOLS || dsp_pll.volumeSine == 0)
	    read_pll_symbols ();

	if (group & PLL_TAUPAC){
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- PLL_TAU_PAC --\n");
	    double tau = read_pll_variable32 (dsp_pll.Tau_PAC);
	    if (tau > 0.)
		pll.Tau_PAC      = CPN(22)*1.5e-5 / read_pll_variable32 (dsp_pll.Tau_PAC);
	    else
		pll.Tau_PAC      = 0.;
		
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll Tau_PAC = %g s\n", pll.Tau_PAC);
	}

	if (group & PLL_SINE){
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- PLL_SINE --\n");
	    pll.deltaReT     = read_pll_variable32 (dsp_pll.deltaReT);
	    pll.deltaImT     = read_pll_variable32 (dsp_pll.deltaImT);

	    // pll.FSineHz      = pll.deltaImT*150000./(2.*M_PI);
	    // re = CPN(31), im = 2pi Freq / 150000

	    pll.FSineHz      = read_pll_variable32 (dsp_pll.PI_Phase_Out)*150000./(CPN(29)*2.*M_PI);
	    pll.PI_Phase_Out = pll.FSineHz;
	    pll.volumeSine     = read_pll_variable32 (dsp_pll.volumeSine)*10./CPN(22);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll deltaReT = %g\n", pll.deltaReT);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll deltaImT = %g\n", pll.deltaImT);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll PI_Phase_Out = %g Hz (=FSineHz)\n", pll.PI_Phase_Out);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll volumeSine   = %g V\n", pll.volumeSine);
	
	}

	if (group & PLL_CONTROLLER_PHASE){
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- PLL_CONTROLLER_PHASE --\n");
	    pll.ctrlmode_Phase = read_pll_variable32 (dsp_pll.ctrlmode_Phase);
	    pll.setpoint_Phase = read_pll_variable32 (dsp_pll.setpoint_Phase)*180./(CPN(22)*M_PI);
	    pll.corrmax_Phase  = read_pll_variable64 (dsp_pll.corrmax_Phase)*150000./(CPN(58)*2.*M_PI);
	    pll.corrmin_Phase  = read_pll_variable64 (dsp_pll.corrmin_Phase)*150000./(CPN(58)*2.*M_PI);
	    pll.memI_Phase     = read_pll_variable64 (dsp_pll.memI_Phase)*150000./(CPN(58)*2.*M_PI);
	    // pll.icoef_Phase    = read_pll_variable32 (dsp_pll.icoef_Phase);
	    // = ISign * CPN(29)*pow(10.,Igain/20.);

	    // pll.pcoef_Phase    = read_pll_variable32 (dsp_pll.pcoef_Phase);
	    // = PSign * CPN(29)*pow(10.,Pgain/20.);
		
	    pll.errorPI_Phase  = read_pll_variable32 (dsp_pll.errorPI_Phase);

	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- ctrlmode_Phase = %d : %s\n", pll.ctrlmode_Phase, pll.ctrlmode_Phase?"ON":"OFF");
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- setpoint_Phase = %g\n", pll.setpoint_Phase);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- corrmin_Phase = %g\n", pll.corrmax_Phase);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- corrmax_Phase = %g\n", pll.corrmin_Phase);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- memI_Phase = %g\n", pll.memI_Phase);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- errorPI_Phase = %g\n", pll.errorPI_Phase);
	}

	if (group & PLL_CONTROLLER_AMPLITUDE){
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- PLL_CONTROLLER_AMPLITIDE --\n");
	    pll.ctrlmode_Amp = read_pll_variable32 (dsp_pll.ctrlmode_Amp);
		
	    pll.setpoint_Amp = read_pll_variable32 (dsp_pll.setpoint_Amp)*10./(CPN(29));
	    pll.corrmax_Amp  = read_pll_variable64 (dsp_pll.corrmax_Amp)*10./CPN(58);
	    pll.corrmin_Amp  = read_pll_variable64 (dsp_pll.corrmin_Amp)*10./CPN(58);
	    pll.memI_Amp     = read_pll_variable64 (dsp_pll.memI_Amp)*10./CPN(58);
	    // pll.icoef_Amp    = read_pll_variable32 (dsp_pll.icoef_Amp);
	    // = ISign * CPN(29)*pow(10.,Igain/20.);
		
	    // pll.pcoef_Amp    = read_pll_variable32 (dsp_pll.pcoef_Amp);
	    // = PSign * CPN(29)*pow(10.,Pgain/20.);
		
	    pll.errorPI_Amp  = read_pll_variable32 (dsp_pll.errorPI_Amp);

	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- ctrlmode_Amp = %d : %s\n", pll.ctrlmode_Amp, pll.ctrlmode_Amp?"ON":"OFF");
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- setpoint_Amp = %g V\n", pll.setpoint_Amp);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- corrmin_Amp = %g V\n", pll.corrmax_Amp);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- corrmax_Amp = %g V\n", pll.corrmin_Amp);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- memI_Amp = %g\n", pll.memI_Amp);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- errorPI_Amp = %g V\n", pll.errorPI_Amp);
	}

	if (group & PLL_OPERATION){
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- PLL_OPERATION --\n");
	    pll.LPSelect_Phase = read_pll_variable32 (dsp_pll.LPSelect_Phase);
	    pll.LPSelect_Amp   = read_pll_variable32 (dsp_pll.LPSelect_Amp);

	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- LPSelect_Phase = %d\n", pll.LPSelect_Phase);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- LPSelect_Amp   = %d\n", pll.LPSelect_Amp);

	    // 0: Excitation Frequency
	    // 1: Resonator Phase
	    // 2: Excitation Amplitude
	    // 3: Resonator Amplitude
	    double factor2dsp[4] = { CPN(29)*2.*M_PI/150000.,
				     CPN(29)*M_PI/180., 
				     CPN(29)/10., 
				     CPN(29)/10. 
	    };
		
	    gint32 x[4];
	    read_pll_array32 (dsp_pll.ClipMin, 4, x);
	    // 2 world
	    for (int i=0; i<4; ++i){
		pll.ClipMin[i] = ((double)x[i]-1.)/factor2dsp[i];
		PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- ClipMin[%d] = %g\n", i, pll.ClipMin[i]);
	    }
	    // 2 DSP ==>  DSPPLL.ClipMin[i] = factor2dsp[i] * x + 1.;
		
	    read_pll_array32 (dsp_pll.ClipMax, 4, x);
	    for (int i=0; i<4; ++i){
		pll.ClipMax[i] =  ((double)x[i]+1.)/factor2dsp[i];
		PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::read_pll -- ClipMax[%d] = %g\n", i, pll.ClipMax[i]);
	    }
	}

	if (group & PLL_READINGS){
	    PAC_DEBUGLR_PRINT ("sranger_mk3_hwi_dev::read_pll -- PLL_READINGS --\n");
	    gint32 F64[4];
	    double factor[4] = { 150000./(CPN(29)*2.*M_PI), // Excit. Freq
				 180./(CPN(29)*M_PI), // ResPhase
				 10./CPN(29), // ResAmp LP
				 10./CPN(29)  // ExecAmp LP
	    };

	    read_pll_array32 (dsp_pll.Filter64Out, 4, F64);
	    for (int i=0; i<4; ++i)
		pll.Filter64Out[i] = (double)F64[i] * factor[i];

	    PAC_DEBUGLR_PRINT ("sranger_mk3_hwi_dev::read_pll -- Filter64Out[0] excitation = %g Hz\n",  pll.Filter64Out[F64_Excitation]);
	    PAC_DEBUGLR_PRINT ("sranger_mk3_hwi_dev::read_pll -- Filter64Out[1] ResPhaseLP = %g deg\n", pll.Filter64Out[F64_ResPhaseLP]);
	    PAC_DEBUGLR_PRINT ("sranger_mk3_hwi_dev::read_pll -- Filter64Out[2] ResAmpLP   = %g V\n",   pll.Filter64Out[F64_ResAmpLP]);
	    PAC_DEBUGLR_PRINT ("sranger_mk3_hwi_dev::read_pll -- Filter64Out[3] ExecAmpLP  = %g V\n",   pll.Filter64Out[F64_ExecAmpLP]);

	    // life Monitoring
	    pll.phase          = read_pll_variable32 (dsp_pll.phase) * 180./(CPN(22)*M_PI);
	    pll.amp_estimation = read_pll_variable32 (dsp_pll.amp_estimation) * 10./CPN(22);
//		pll.InputFiltered  = read_pll_variable32 (dsp_pll.InputFiltered);
//		pll.PI_Phase_Out   = read_pll_variable32 (dsp_pll.PI_Phase_Out);
//		pll.volumeSine     = read_pll_variable32 (dsp_pll.volumeSine);
//		pll.SineOut0       = read_pll_variable32 (dsp_pll.SineOut0);
	}

	return 0;
    } // returns 0 if PLL capability available, else -1

    int read_pll_signal1 (PAC_control &pll, int n, double scale=1., gint flag=FALSE){
	pll.blcklen = read_pll_variable32i (dsp_pll.blcklen);

	if (pll.blcklen == -1){
	    if (n > 0 && n <= PAC_BLCKLEN){
		read_pll_array32 (dsp_pll.Signal1, n, pll.tmp_array);
		PAC_DEBUGL0_PRINT ("adr  Signal1=%x\n", dsp_pll.Signal1);
		PAC_DEBUGL0_PRINT ("adr pSignal1=%x\n", dsp_pll.pSignal1);
		PAC_DEBUGL0_PRINT ("--- pSignal1=%x\n", (gint32)read_pll_variable32 (dsp_pll.pSignal1));
		if(mask16[0])
		    for (int i=0; i<n; ++i)
			pll.Signal1[i] = (double)(pll.tmp_array[i]&0xffff) * scale;
		else
		    for (int i=0; i<n; ++i)
			pll.Signal1[i] = (double)pll.tmp_array[i] * scale;
		for (int i=0; i<n; ++i)
		    pll.Signal1[i] = (double)pll.tmp_array[i] * scale;
	    }
	    if (flag)
		set_blcklen (n);
	    return 0;
	}
	return -1;
    }
    
    int read_pll_signal2 (PAC_control &pll, int n, double scale=1., gint flag=FALSE){
	pll.blcklen = read_pll_variable32i (dsp_pll.blcklen);
	
	if (pll.blcklen == -1){
	    if (n > 0 && n <= PAC_BLCKLEN){
		read_pll_array32 (dsp_pll.Signal2, n, pll.tmp_array);
		PAC_DEBUGL0_PRINT ("adr  Signal2=%x\n", dsp_pll.Signal2);
		PAC_DEBUGL0_PRINT ("adr pSignal2=%x\n", dsp_pll.pSignal2);
		PAC_DEBUGL0_PRINT ("--- pSignal2=%x\n", (gint32)read_pll_variable32 (dsp_pll.pSignal2));
		if(mask16[0])
		    for (int i=0; i<PAC_BLCKLEN; ++i)
			pll.Signal2[i] = (double)(pll.tmp_array[i]&0xffff) * scale;
		else
		    for (int i=0; i<PAC_BLCKLEN; ++i)
			pll.Signal2[i] = (double)pll.tmp_array[i] * scale;
	    }
	    if (flag)
		set_blcklen (n);
	    return 0;
	}
	return -1;
    }

    int write_pll (PAC_control &pll, PLL_GROUP group){
	static int wait=0;
	static int pll_old_init=1;
	static PAC_control pll_old;
	if (pll_old_init){
	    read_pll (pll_old, PLL_ALL);
	    pll_old_init=0;
	}


	if (group & PLL_SYMBOLS || dsp_pll.volumeSine == 0){
	    PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- read symbols\n");
	    read_pll_symbols ();
	}

	if (group & PLL_TAUPAC){
	    PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- PLL_TAUPAC\n");
	    if (pll.Tau_PAC != pll_old.Tau_PAC){
		PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- TAU=%g s  >>  %d\n", pll.Tau_PAC, (int)(CPN(22)*1.5e-5/pll.Tau_PAC));
		write_pll_variable32 (dsp_pll.Tau_PAC, (CPN(22)*1.5e-5)/pll.Tau_PAC); // Tau[s]
		pll_old.Tau_PAC = pll.Tau_PAC;
	    } else { PAC_DEBUGL1_PRINT ("-- no change Tau_PAC.\n"); }
	}

	if (group & PLL_SINE){
	    PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- PLL_SINE\n");
	    PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- VolumeSine=%g V  >>  %d\n",pll.volumeSine,   (int)(CPN(22)*pll.volumeSine/10.));
	    write_pll_variable32 (dsp_pll.volumeSine, CPN(22)*pll.volumeSine/10.);

	    if (pll.FSineHz != pll_old.FSineHz && !pll.ctrlmode_Phase){
		PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- Sine Frequency=%g Hz\n", pll.FSineHz);
		double re = round (CPN(31) * cos (2.*M_PI*pll.FSineHz/150000.));
		double im = round (CPN(31) * sin (2.*M_PI*pll.FSineHz/150000.));
			
		PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- deltaReT= %.0f\n", re);
		write_pll_variable32 (dsp_pll.deltaReT, re);
		PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- deltaImT= %.0f\n", im);
		write_pll_variable32 (dsp_pll.deltaImT, im);
		// re = CPN(31), im = 2pi Freq / 150000
			
		PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- Sine PI_Phase_Out=%g deg  >>  %.0f\n",pll.PI_Phase_Out, round(CPN(29)*2.*M_PI*pll.FSineHz/150000.));
		write_pll_variable32 (dsp_pll.PI_Phase_Out, round (CPN(29)*2.*M_PI*pll.FSineHz/150000.));

		pll_old.FSineHz = pll.FSineHz;

		PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll ==> Exec ChangeFreqHL()\n");
		lseek (dsp, magic_data.PLL_lookup, SRANGER_MK23_SEEK_DATA_SPACE | SRANGER_MK23_SEEK_ATOMIC);
		gint32 start_call[2]={1,0}; // => exec ChangeFreqHL () on DSP after adjused Re/Im.
		CONV_32 (start_call[0]);
		CONV_32 (start_call[1]);
		sr_write (dsp, &start_call, 2*sizeof (gint32)); 

//			if (ioctl(dsp, SRANGER_MK2_IOCTL_KERNEL_EXEC, Address of ChangeFreqHL  ) < 0){
//				PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::write_pll:  ERROR K_EXEC call to ChangeFreqFB()\n");
//			}
	    } else { PAC_DEBUGL1_PRINT ("-- no change FSineHz or Phase Controller engaged.\n"); }
	}

	if (group & PLL_CONTROLLER_PHASE){
	    if (wait) return -1;
	    wait=1;
	    PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- PLL_CONTROLLER_PHASE\n");
	    if (pll.ctrlmode_Phase == 1 && pll_old.ctrlmode_Phase == 0){
		PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll PHASE FB: %d ---> ON\n", pll.ctrlmode_Phase);
		write_pll_variable32 (dsp_pll.errorPI_Phase, 0.);
		write_pll_variable64 (dsp_pll.corrmax_Phase, CPN(58)*2.*M_PI*pll.ClipMax[0]/150000.);
		write_pll_variable64 (dsp_pll.corrmin_Phase, CPN(58)*2.*M_PI*pll.ClipMin[0]/150000.);
		write_pll_variable64 (dsp_pll.memI_Phase, CPN(58)*2.*M_PI*pll.FSineHz/150000.);
		write_pll_variable32 (dsp_pll.ctrlmode_Phase, pll.ctrlmode_Phase);
		pll_old.ctrlmode_Phase = 1;
	    } else {
		PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll PHASE FB: %d ---> OFF\n", pll.ctrlmode_Phase);
		pll_old.ctrlmode_Phase = 0;
		write_pll_variable32 (dsp_pll.ctrlmode_Phase, pll.ctrlmode_Phase);
	    }
	    write_pll_variable32 (dsp_pll.setpoint_Phase, CPN(22)*M_PI*pll.setpoint_Phase/180.);

	    if (group & PLL_CONTROLLER_PHASE_AUTO){
		if (pll_old.auto_set_BW_Phase == pll.auto_set_BW_Phase) { wait=0; return -1; }
		pll_old.auto_set_BW_Phase = pll.auto_set_BW_Phase;
		double cp = 20. * log10 (1.6575e-5  * pll.auto_set_BW_Phase);
		double ci = 20. * log10 (1.7357e-10 * pll.auto_set_BW_Phase*pll.auto_set_BW_Phase);

		GtkWidget *dialog = gtk_message_dialog_new (NULL,
							    GTK_DIALOG_DESTROY_WITH_PARENT,
							    GTK_MESSAGE_INFO,
							    GTK_BUTTONS_YES_NO,
							    "Auto Set Phase: CP=%g dB, CI=%g dB",
							    cp, ci
		    );
		if (gtk_dialog_run (GTK_DIALOG (dialog)) == GTK_RESPONSE_YES){
		    pll.cp_gain_Phase = cp;
		    pll.ci_gain_Phase = ci;
		}
		gtk_widget_destroy (dialog);
		PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- PLL_CONTROLLER_PHASE AUTO SET...\n");
	    }
	    write_pll_variable32 (dsp_pll.icoef_Phase, pll.signum_ci_Phase * CPN(29)*pow (10.,pll.ci_gain_Phase/20.));
	    // = ISign * CPN(29)*pow(10.,Igain/20.);
		
	    write_pll_variable32 (dsp_pll.pcoef_Phase, pll.signum_cp_Phase * CPN(29)*pow (10.,pll.cp_gain_Phase/20.));
	    // = PSign * CPN(29)*pow(10.,Pgain/20.);

	    PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- PLL_CONTROLLER_PHASE SET: Set=%g deg  CP=%g dB, CI=%g dB\n", 
			       pll.setpoint_Phase, pll.cp_gain_Phase, pll.ci_gain_Phase);
	    wait=0;
	}

/*
  PAC at 15us !!!

  Kp = 20*log10(1.6575e-5*Fc)
  Ki = 20*log10(1.7357e-10*Fc^2)

  Where Fc is the desired bandwidth of the controller in Hz (the suggested range is between 1.5 Hz
  to 4.5kHz).
  These gains can be used directly in the P and I formulas (values Pgain and Igain). Note that the
  maximum value for both gains is +12 dB. The gain must be clipped at +12dB if the maximum
  value is reached. Most of the time the P gain reaches the maximum before the I gain. In this
  case, the reduction applied on the P gain must be applied on the I gain to assure a stable
  behavior of the controller.
*/

	if (group & PLL_CONTROLLER_AMPLITUDE){
	    if (wait) return -1;
	    wait=1;
	    PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- PLL_CONTROLLER_AMPLITIDE\n");
	    if (pll.ctrlmode_Amp == 1 && pll_old.ctrlmode_Amp == 0){
		PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll AMPLITUDE FB: %d\n", pll.ctrlmode_Amp);
		write_pll_variable32 (dsp_pll.errorPI_Amp, 0.);
		write_pll_variable64 (dsp_pll.corrmax_Amp, CPN(58)*pll.ClipMax[2]/10.);
		write_pll_variable64 (dsp_pll.corrmin_Amp, CPN(58)*pll.ClipMin[2]/10.);
		write_pll_variable64 (dsp_pll.memI_Amp, CPN(58)*pll.setpoint_Amp/10);
		write_pll_variable32 (dsp_pll.ctrlmode_Amp, pll.ctrlmode_Amp);
		pll_old.ctrlmode_Amp = 1;
	    } else {
		PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll AMPLITUDE FB: %d\n", pll.ctrlmode_Amp);
		pll_old.ctrlmode_Amp = 0;
		write_pll_variable32 (dsp_pll.ctrlmode_Amp, pll.ctrlmode_Amp);
	    }
	    write_pll_variable32 (dsp_pll.setpoint_Amp, CPN(29)*pll.setpoint_Amp/10.);

	    if (group & PLL_CONTROLLER_AMPLITUDE_AUTO){
		if (pll_old.auto_set_BW_Amp == pll.auto_set_BW_Amp) { wait=0; return -1; }
		pll_old.auto_set_BW_Amp = pll.auto_set_BW_Amp;
		double Q = 30000.;     // Q-factor
		double F0 = pll.FSineHz; // Res. Freq
		double Fc = pll.auto_set_BW_Amp; // 1.5 .. 10Hz
		double gainres = 1.;
		double cp = 20. * log10 (0.08045   * Q*Fc / (gainres*F0));
		double ci = 20. * log10 (8.4243e-7 * Q*Fc*Fc / (gainres*F0));
		GtkWidget *dialog = gtk_message_dialog_new (NULL,
							    GTK_DIALOG_DESTROY_WITH_PARENT,
							    GTK_MESSAGE_INFO,
							    GTK_BUTTONS_YES_NO,
							    "Auto Set Amp: CP=%g dB, CI=%g dB",
							    cp, ci
		    );
		if (gtk_dialog_run (GTK_DIALOG (dialog)) == GTK_RESPONSE_YES){
		    pll.cp_gain_Amp = cp;
		    pll.ci_gain_Amp = ci;
		}
		gtk_widget_destroy (dialog);
		PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- PLL_CONTROLLER_AMPLITUDE AUTO SET...\n");
	    }

	    write_pll_variable32 (dsp_pll.icoef_Amp, pll.signum_ci_Amp * CPN(29)*pow (10.,pll.ci_gain_Amp/20.));
	    // = ISign * CPN(29)*pow(10.,Igain/20.);
		
	    write_pll_variable32 (dsp_pll.pcoef_Amp, pll.signum_cp_Amp * CPN(29)*pow (10.,pll.cp_gain_Amp/20.));
	    // = PSign * CPN(29)*pow(10.,Pgain/20.);
	    PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- PLL_CONTROLLER_AMPLITUDE AUTO SET: Set=%g V CP=%g dB, CI=%g dB\n",
			       pll.setpoint_Amp, pll.cp_gain_Amp, pll.ci_gain_Amp);
	    wait=0;
	}
/*
  Kp = 20*log10(0.08045*QFc/(Gain_res*F0))
  Ki = 20*log10(8.4243e-7*QFc^2/(Gain_res*F0))
  Where :
  Gainres is the gain of the resonator at the resonance
  Q is the Q factor of the resonator
  F0 is the frequency at the resonance in Hz
  Fc is the desired bandwidth of the controller in Hz (the suggested range is between 1.5 Hz to
  10Hz).
  These gains can be used directly in the P and I formulas (values PgainAmp and IgainAamp). Note that
  the maximum value for both gains is +12 dB. The gain must be clipped at +12dB if the maximum
  value is reached. Most of the time the P gain reaches the maximum before the I gain. In this
  case, the reduction applied on the P gain must be applied on the I gain to assure a stable
  behavior of the controller.
*/

	if (group & PLL_OPERATION){
	    PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- PLL_OPERATION\n");

	    write_pll_variable32 (dsp_pll.LPSelect_Phase, pll.LPSelect_Phase);
	    write_pll_variable32 (dsp_pll.LPSelect_Amp, pll.LPSelect_Amp);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::write_pll -- LPSelect_Phase = %d\n", pll.LPSelect_Phase);
	    PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::write_pll -- LPSelect_Amp   = %d\n", pll.LPSelect_Amp);


	    // 0: Excitation Frequency
	    // 1: Resonator Phase
	    // 2: Excitation Amplitude
	    // 3: Resonator Amplitude
	    double factor2dsp[4] = { CPN(29)*2.*M_PI/150000.,
				     CPN(29)*M_PI/180., 
				     CPN(29)/10., 
				     CPN(29)/10. 
	    };
		
	    gint32 x[4];
	    // 2 world
	    for (int i=0; i<4; ++i){
		x[i] = (gint32)(pll.ClipMin[i]*factor2dsp[i]+1.);
		PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- ClipMin[%d] = %d (%g)\n", i, x[i], pll.ClipMin[i]);
	    }
	    write_pll_array32 (dsp_pll.ClipMin, 4, x);
		
	    // 2 DSP ==>  DSPPLL.ClipMin[i] = factor2dsp[i] * x + 1.;
		
	    for (int i=0; i<4; ++i){
		x[i] = (gint32)(pll.ClipMax[i]*factor2dsp[i]+1.);
		PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- ClipMax[%d] = %d (%g)\n", i, x[i], pll.ClipMax[i]);
	    }
	    write_pll_array32 (dsp_pll.ClipMax, 4, x);
	}
		
//	write_pll_variable32 (dsp_pll.blcklen, pll.blcklen);
//	read_pll_arrya32 (dsp_pll.Signal1, pll.blcklen, pll.Signal1);
//	read_pll_arrya32 (dsp_pll.Signal2, pll.blcklen, pll.Signal2);

	return 0;
    }

    void set_blcklen (int len){
	write_pll_variable32 (dsp_pll.blcklen, (gint32)len);
    }

#define MK__i32_off(n) ((n)<<2)
#define MK__i16_off(n) ((n)<<1)
    void set_scope (int s1, int s2){
	mask16[0] = mask16[1] = 0;
	if (s1 > 18)
	    mask16[0] = 1;
	if (s2 > 18)
	    mask16[1] = 1;

	if (s1 >= 0)
	    switch (s1){
	    case 0: write_pll_variable32 (dsp_pll.pSignal1, (gint32)dsp_pll.Filter64Out+0); break;
	    case 1: write_pll_variable32 (dsp_pll.pSignal1, (gint32)dsp_pll.Filter64Out+4); break;
	    case 2: write_pll_variable32 (dsp_pll.pSignal1, (gint32)dsp_pll.Filter64Out+8); break;
	    case 3: write_pll_variable32 (dsp_pll.pSignal1, (gint32)dsp_pll.Filter64Out+12); break;
	    case 4: write_pll_variable32 (dsp_pll.pSignal1, (gint32)dsp_pll.amp_estimation); break;
	    case 5: write_pll_variable32 (dsp_pll.pSignal1, (gint32)dsp_pll.phase); break;
	    case 6: write_pll_variable32 (dsp_pll.pSignal1, (gint32)dsp_pll.SineOut0); break;
	    case 7: write_pll_variable32 (dsp_pll.pSignal1, (gint32)dsp_pll.InputFiltered); break;
	    case 8: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.feedback + MK__i32_off (4))); break; // cb_Ic
	    case 9: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.feedback + MK__i32_off (19))); break; // z32neg
	    case 10: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.feedback + MK__i32_off (12))); break; // I_iir
	    case 11: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.feedback + MK__i32_off (17))); break; // I_avg
	    case 12: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.feedback + MK__i32_off (18))); break; // I_rms
	    case 13: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.feedback_mixer + MK__i32_off (26))); break; // delta
	    case 14: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.scan + MK__i32_off (30))); break; // xyz_vec[0]
	    case 15: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.scan + MK__i32_off (31))); break; // xyz_vec[1]
	    case 16: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.scan + MK__i32_off (32))); break; // xyz_vec[2]
	    case 17: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.scan + MK__i32_off (33))); break; // xy_r_vec[0]
	    case 18: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.scan + MK__i32_off (34))); break; // xy_r_vec[1]
	    case 19: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_in + MK__i16_off (0))); break; // IN_0
	    case 20: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_out + MK__i16_off (0))); break; // OUT_0
	    case 21: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_in + MK__i16_off (1))); break; // IN_0
	    case 22: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_out + MK__i16_off (1))); break; // OUT_0
	    case 23: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_in + MK__i16_off (2))); break; // IN_0
	    case 24: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_out + MK__i16_off (2))); break; // OUT_0
	    case 25: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_in + MK__i16_off (3))); break; // IN_0
	    case 26: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_out + MK__i16_off (3))); break; // OUT_0
	    case 27: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_in + MK__i16_off (4))); break; // IN_0
	    case 28: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_out + MK__i16_off (4))); break; // OUT_0
	    case 29: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_in + MK__i16_off (5))); break; // IN_0
	    case 30: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_out + MK__i16_off (5))); break; // OUT_0
	    case 31: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_in + MK__i16_off (6))); break; // IN_0
	    case 32: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_out + MK__i16_off (6))); break; // OUT_0
	    case 33: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_in + MK__i16_off (7))); break; // IN_0
	    case 34: write_pll_variable32 (dsp_pll.pSignal1, (gint32)(magic_data.AIC_out + MK__i16_off (7))); break; // OUT_0
	    }
	else
	    write_pll_variable32 (dsp_pll.pSignal1, (gint32)(-s1));

	if (s2 >= 0)
	    switch (s2){
	    case 0: write_pll_variable32 (dsp_pll.pSignal2, (gint32)dsp_pll.Filter64Out+0); break;
	    case 1: write_pll_variable32 (dsp_pll.pSignal2, (gint32)dsp_pll.Filter64Out+4); break;
	    case 2: write_pll_variable32 (dsp_pll.pSignal2, (gint32)dsp_pll.Filter64Out+8); break;
	    case 3: write_pll_variable32 (dsp_pll.pSignal2, (gint32)dsp_pll.Filter64Out+12); break;
	    case 4: write_pll_variable32 (dsp_pll.pSignal2, (gint32)dsp_pll.amp_estimation); break;
	    case 5: write_pll_variable32 (dsp_pll.pSignal2, (gint32)dsp_pll.phase); break;
	    case 6: write_pll_variable32 (dsp_pll.pSignal2, (gint32)dsp_pll.SineOut0); break;
	    case 7: write_pll_variable32 (dsp_pll.pSignal2, (gint32)dsp_pll.InputFiltered); break;
	    case 8: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.feedback + MK__i32_off (4))); break; // cb_Ic
	    case 9: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.feedback + MK__i32_off (19))); break; // z32neg
	    case 10: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.feedback + MK__i32_off (12))); break; // I_iir
	    case 11: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.feedback + MK__i32_off (17))); break; // I_avg
	    case 12: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.feedback + MK__i32_off (18))); break; // I_rms
	    case 13: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.feedback_mixer + MK__i32_off (26))); break; // delta
	    case 14: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.scan + MK__i32_off (30))); break; // xyz_vec[0]
	    case 15: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.scan + MK__i32_off (31))); break; // xyz_vec[1]
	    case 16: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.scan + MK__i32_off (32))); break; // xyz_vec[2]
	    case 17: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.scan + MK__i32_off (33))); break; // xy_r_vec[0]
	    case 18: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.scan + MK__i32_off (34))); break; // xy_r_vec[1]
	    case 19: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_in + MK__i16_off (0))); break; // IN_0
	    case 20: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_out + MK__i16_off (0))); break; // OUT_0
	    case 21: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_in + MK__i16_off (1))); break; // IN_0
	    case 22: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_out + MK__i16_off (1))); break; // OUT_0
	    case 23: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_in + MK__i16_off (2))); break; // IN_0
	    case 24: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_out + MK__i16_off (2))); break; // OUT_0
	    case 25: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_in + MK__i16_off (3))); break; // IN_0
	    case 26: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_out + MK__i16_off (3))); break; // OUT_0
	    case 27: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_in + MK__i16_off (4))); break; // IN_0
	    case 28: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_out + MK__i16_off (4))); break; // OUT_0
	    case 29: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_in + MK__i16_off (5))); break; // IN_0
	    case 30: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_out + MK__i16_off (5))); break; // OUT_0
	    case 31: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_in + MK__i16_off (6))); break; // IN_0
	    case 32: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_out + MK__i16_off (6))); break; // OUT_0
	    case 33: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_in + MK__i16_off (7))); break; // IN_0
	    case 34: write_pll_variable32 (dsp_pll.pSignal2, (gint32)(magic_data.AIC_out + MK__i16_off (7))); break; // OUT_0
	    }
	else
	    write_pll_variable32 (dsp_pll.pSignal2, (gint32)(-s2));
    }

    void setup_step_response (double dPhase, double dAmplitude){
	PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: setup_step_response %g Deg, %g V\n", dPhase, dAmplitude);

	double re=0.;
	gint32 start_call[2]={0,0}; // => exec ChangeFreqHL () on DSP after adjused Re/Im.

	if (dPhase > 0.)
	    re = CPN(29) * dPhase * M_PI / 180.;
	if (dAmplitude > 0.)
	    re = CPN(29) * dAmplitude / 10.;
			
	PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll -- deltaReT= %d\n", (int)re);
	write_pll_variable32 (dsp_pll.deltaReT, re);
			
	lseek (dsp, magic_data.PLL_lookup, SRANGER_MK23_SEEK_DATA_SPACE | SRANGER_MK23_SEEK_ATOMIC);
	if (dAmplitude > 0.){
	    start_call[0]=4;
	    PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll ==> exec TestAmpPIRest_HL()\n");
	} else {
	    start_call[0]=3;
	    PAC_DEBUGL1_PRINT ("SR-MK3-HwI-PAC:: write_pll ==> exec TestPhasePIResp_HL()\n");
	} 

	CONV_32 (start_call[0]);
	CONV_32 (start_call[1]);
	sr_write (dsp, &start_call, 2*sizeof (gint32)); 

//			if (ioctl(dsp, SRANGER_MK2_IOCTL_KERNEL_EXEC, Address of ChangeFreqHL  ) < 0){
//				PAC_DEBUGL1_PRINT ("sranger_mk3_hwi_dev::write_pll:  ERROR K_EXEC call to ChangeFreqFB()\n");
//			}
    }

protected:
    int dsp; // connection to SRanger
    SPM_MAGIC_DATA_LOCATIONS_MK3 magic_data;
    int target;
    int swap_flg;
    int mask16[2];

private:
    gchar *productid;

protected:

    SPM_STATEMACHINE_MK3 dsp_state;
    PLL_LOOKUP           dsp_pll; // PLL controls (MK3-Pro only A810 or A810/TCO high precision)

};


// ======================= SCOPE ==============================

#define BLOCK_LENGTH    10000


class PlotSRSignal : public Gtk::Window
{
public:
    PlotSRSignal();
    virtual ~PlotSRSignal();

    void setup_scope();
    void setup_tune();
    void setup_stepresponse();
    void setup_mode(){
	if (scope)
	    setup_scope ();
	else if (step)  
	    setup_stepresponse ();
	else if (tune)
	    setup_tune ();
	else {
	    g_print ("PACscope Version " VERSION "\n");
	    g_print ("Error: please seletced operation mode, one of scope, tune or stepresponse. [s%d,t%d,p%d]\nByby.\n", scope, tune, step);
	    exit (0);
	}
    };

    void do_fft_s1(){
	int num = scope_len;

	// get memory for complex data
//	double *in  = new double [num];
	fftw_complex *out = new fftw_complex [num];

	// create plan for fft
	fftw_plan plan = fftw_plan_dft_r2c_1d (num, pll.Signal1, out, FFTW_ESTIMATE);
	if (plan == NULL)
		return;

	// compute 1D fourier transform for every row
	// compute transform
	fftw_execute (plan);

	// convert complex data to image row
	// scale data to 16Bit integer
	// reorder data that freq 0 is in the middle and positive freq go to the right

	int i=0;
	for (int col = num/2-1; col >= 0; --col){
	    pll.Signal1[i] = ( c_re(out[col])*c_re(out[col]) + c_im(out[col])*c_im(out[col]) );
	    pll.Signal1[i+1] = pll.Signal1[i];
	    i+=2;
	}

    
	// delete plan:
	fftw_destroy_plan (plan);

	// free temp data memory
//	delete in;
	delete out;
    };

    bool timer_callback_scope(){
	static int ton=0;
	static int s1_last=-1;
	static int s2_last=-1;
	static int count=-20;
	double x0= 0.;
	double ex= 100.;
	double y0= 0.;
	double yt= 100.;
	double yb= -100.;

	int num=0;
	
	if (!m_chk_run.get_active()) return 1;
	++loop;
	
	scope_len     = (int)m_HScale_N.get_adjustment()->get_value ();
	double trigger_level = (int)m_HScale_Lv.get_adjustment()->get_value ();
	
	num = scope_len; 
	if (num >= PAC_BLCKLEN) num = PAC_BLCKLEN;
	if (num < 0) num = 1;
	
	if (m_chk_trigger.get_active ())
	    scope_trigger = TRUE;
	else
	    scope_trigger = FALSE;
	
	while (sr->read_pll_signal1 (pll, num, signal_scale_factor[scope_s1]));
	while (sr->read_pll_signal2 (pll, num, signal_scale_factor[scope_s2]));

	sr->set_scope (scope_pA1, scope_pA2);
	sr->set_blcklen (scope_len-1);

	if (m_chk_fft.get_active ())
	    do_fft_s1 ();
	
	// some base line math
	double S1_mean = 0.;
	double S1_rms = 0.;
	double S2_mean = 0.;
	double S2_rms = 0.;
	for (int i=0; i<num; ++i){
	    S1_mean += pll.Signal1[i];
	    S2_mean += pll.Signal2[i];
	}
	S1_mean /= num;
	S2_mean /= num;
	if (m_chk_S1_auto.get_active())
	     S1_scale[0] =  S1_scale[1] = pll.Signal1[0];
	if (m_chk_S2_auto.get_active())
	     S2_scale[0] =  S2_scale[1] = pll.Signal2[0];
	    
	for (int i=0; i<num; ++i){
	    double p = pll.Signal1[i] - S1_mean;
	    S1_rms += p*p;
	    p = pll.Signal2[i] - S2_mean;
	    S2_rms += p*p;
	    if (m_chk_S1_auto.get_active()){
		p = pll.Signal1[i];
		if (p > S1_scale[0])
		    S1_scale[0] = p;
		if (p < S1_scale[1])
		    S1_scale[1] = p;
	    }
	    if (m_chk_S2_auto.get_active()){
		p = pll.Signal2[i];
		if (p > S2_scale[0])
		    S2_scale[0] = p;
		if (p < S2_scale[1])
		    S2_scale[1] = p;
	    }
	}
	S1_rms /= num;
	S2_rms /= num;

	int td = 0;
	double tlv = trigger_level > -10. ? trigger_level : S1_mean;
	if (scope_trigger){
	    int it=num/4;
	    for (; it<3*num/4; ++it)
		if (pll.Signal1[it-1] < tlv && pll.Signal1[it] >= tlv)
		    break;
	    td = it-num/2;
	    for (int i=num/4+td-1; i<=3*num/4+td+1; ++i){
		pll.x_array[num-i-1]=(i-it)/150.; // absolut X
//		pll.x_array_x[num-i-1]=(i-it)/150.;
	    }
	    for (int j=0; j<num/2; ++j)
		pll.Signal1x[j] = 0.95*pll.Signal1x[j] + 0.05*pll.Signal1[num/4+td+j];
	    myCurve1->set_data(&pll.x_array[num/4-td], &pll.Signal1[num/4+td], num/2);
	    myCurve2->set_data(&pll.x_array[num/4-td], &pll.Signal2[num/4+td], num/2);
	    myCurve1x->set_data(&pll.x_array[num/4-td], &pll.Signal1x[0], num/2);
	    myCurve1x->set_enabled(TRUE);
	    if (!ton){
		m_plot.scale(PlotMM::AXIS_BOTTOM)->set_autoscale(false);
		m_plot.scale(PlotMM::AXIS_BOTTOM)->set_range((-num/4.)/150., (num/4.)/150.);
		ton=true;
	    }
	} else {
	    ton = 0;
	    memset (pll.Signal1x, 0, sizeof (pll.Signal1x));
	    for (int i=0; i<num; ++i){
		pll.x_array[num-i-1]=i/150.;
		pll.x_array_x[num-i-1]=i/150.;
	    }
	    myCurve1->set_data(pll.x_array, &pll.Signal1[0], num);
	    myCurve2->set_data(pll.x_array, &pll.Signal2[0], num);
	    myCurve1x->set_enabled(FALSE);
	}
	myCurve1->set_baseline(y0);

	if (scope_s1 != s1_last)
	    m_plot.scale(PlotMM::AXIS_LEFT)->set_enabled(false);
	if (scope_s2 != s2_last)
	    m_plot.scale(PlotMM::AXIS_RIGHT)->set_enabled(false);
	m_plot.scale(PlotMM::AXIS_BOTTOM)->set_enabled(false);

	char tmp[1000];
	sprintf(tmp,"Time [ms] (# %d, step: %d, %d fps, %s [%fms] %f)",
		scope_len, scope_inc, scope_fps, scope_trigger? "Trigger@":"Trigger=Off ", (double)td/150., tlv);
	m_plot.label(PlotMM::AXIS_BOTTOM)->set_text(tmp);
	//	    (0..3: F64[0..3], 4: Amp_est, 5: Phase, 6: SineOut0, 7: In Filt
	sprintf(tmp,"blue: Signal1 [%d: %s]",scope_s1, signal_name[scope_s1>=0 && scope_s1 < USER_ADDRESS? scope_s1:USER_ADDRESS]);
	scope_s1 = scope_s1>=0 && scope_s1 < USER_ADDRESS? scope_s1 : USER_ADDRESS;
	m_plot.label(PlotMM::AXIS_LEFT)->set_text(tmp);
	sprintf(tmp,"red: Signal2 [%d: %s]",scope_s2, signal_name[scope_s2>=0 && scope_s2 < USER_ADDRESS? scope_s2 : USER_ADDRESS]);
	scope_s2 = scope_s2>=0 && scope_s2 < USER_ADDRESS? scope_s2 : USER_ADDRESS;
	m_plot.label(PlotMM::AXIS_RIGHT)->set_text(tmp);


	if (scope_s1 != s1_last){
	    s1_last = scope_s1;
	    m_plot.scale(PlotMM::AXIS_LEFT)->set_enabled(true);
	}
	if (scope_s2 != s2_last){
	    s2_last = scope_s2;
	    m_plot.scale(PlotMM::AXIS_RIGHT)->set_enabled(true);
	}
	m_plot.scale(PlotMM::AXIS_BOTTOM)->set_enabled(true);

	Glib::Timer timer;
	timer.start();

	m_plot.replot();
	timer.stop();
   
	fps_.stop();
	double time= fps_.elapsed();
	fps_.start();
	sprintf(tmp,
		"%.1f fps\n"
		"S1 %12.5f %s mean\n"	
		"S1 %12.5f %s rms\n"
		"S2 %12.5f %s mean\n"
		"S2 %12.5f %s rms\n"
		,1/time,
		S1_mean, signal_unit[scope_s1], S1_rms, signal_unit[scope_s1], 
		S2_mean, signal_unit[scope_s2], S2_rms, signal_unit[scope_s2]);
	l_fps.set_text(tmp);
	print_coords(mx_,my_);
	return 1;
    }

    bool timer_callback_tune(){
	static int count=-20;
	double x0= 0.;
	double ex= 100.;
	double y0= 0.;
	double yt= 100.;
	double yb= -100.;
	double uw = 0.;

	int num=0;

	if (!m_chk_run.get_active()) return 1;
	++loop;    

	int NNN = (int)(tune_span*1000./tune_res_mhz);
	if (NNN > PAC_BLCKLEN) NNN =PAC_BLCKLEN;
	double fspan = tune_span;
	double fi = tune_fc-fspan/2.;
	x0=fi;
	yt=0.;
	y0=0;
	yb=0.;
	ex=fi+fspan;
	if (count >= 0){
	    num = count++;

	    sr->read_pll (pll, PLL_READINGS);
	      
	    pll.x_array[num] = fi + (double)num*fspan/(double)NNN;
	    pll.Signal1[num] = pll.amp_estimation * 1000.;
	    if (num == 0)
		uw = 0.;
	    pll.Signal2[num] = pll.phase + uw;
	    if (num > 1)
		if (fabs (pll.Signal2[num-1] - pll.Signal2[num]) > 180.){
		    pll.Signal2[num] -= uw;
		    if (pll.Signal2[num] > 0)
			uw += -360.;
		    else
			uw += 360.;
		    pll.Signal2[num] += uw;
		}
//	    pll.Signal2[num] = pll.phase < 0. ? pll.phase+360. : pll.phase;
//		while (pll.Signal2[num] > 180.) pll.Signal2[num] -= 360.. 
//		pll.Signal2[num] = pll.phase < 0. ? pll.phase-(180.*floor(pll.phase/-180.)) 
//		    : pll.phase-(180.*floor(pll.phase/180.));
		
	    num++;
	    pll.FSineHz = fi + (double)num*fspan/(double)NNN;
	    sr->write_pll (pll, PLL_SINE);

	    if (count >= NNN)
		count = -20;
	} else {
	    ++count;
	    pll.FSineHz = fi;
	    sr->write_pll (pll, PLL_SINE);
	    char tmp[100];
	    sprintf(tmp,"Starting...\n %d\n %10.3f Hz", count, pll.FSineHz);
	    l_fps.set_text(tmp);
	    return 1;
	}
	myCurve1->set_data(pll.x_array, pll.Signal1, num);
	myCurve2->set_data(pll.x_array, pll.Signal2, num);
	myCurve1->set_baseline(y0);

	Glib::Timer timer;
	timer.start();

	m_plot.replot();
	timer.stop();
   
	fps_.stop();
	double time= fps_.elapsed();
	fps_.start();
	char tmp[100];
	sprintf(tmp,"%.1f fps\n%10.3f Hz\n%.4f mV\n%.2f deg",1/time, pll.FSineHz, pll.Signal1[num-1], pll.Signal2[num-1]);
	l_fps.set_text(tmp);
	print_coords(mx_,my_);
	return 1;
    }
    
    bool timer_callback_step(){
	static int count=-20;
	double x0= 0.;
	double ex= 100.;
	double y0= 0.;
	double yt= 100.;
	double yb= -100.;

	int num=0;

	if (!m_chk_run.get_active()) return 1;
	++loop;

	scope_len = (int)m_HScale_N.get_adjustment()->get_value ();

	num = scope_len; 
	if (num >= PAC_BLCKLEN) num = PAC_BLCKLEN;
	if (num < 0) num = 1;

	while (sr->read_pll_signal1 (pll, num, signal_scale_factor[scope_s1]));
	while (sr->read_pll_signal2 (pll, num, signal_scale_factor[scope_s2]));

	for (int i=0; i<num; ++i){
	    pll.x_array[num-i-1]=i/150.;
	}
	myCurve1->set_data(pll.x_array, pll.Signal1, num);
	myCurve2->set_data(pll.x_array, pll.Signal2, num);
	myCurve1->set_baseline(y0);

	m_plot.scale(PlotMM::AXIS_BOTTOM)->set_enabled(false);
	gchar tmp[1000];
	sprintf(tmp,"Time [ms] (# %d (%g ms), step amp: %d uV, phase: %d mDeg)",
		scope_len, scope_len/150., step_amp, step_phase);
	m_plot.label(PlotMM::AXIS_BOTTOM)->set_text(tmp); 
	m_plot.scale(PlotMM::AXIS_BOTTOM)->set_enabled(true);

	// start next test run

	step_amp   = (int)m_HScale_s_amp.get_adjustment()->get_value ();
	step_phase = (int)m_HScale_s_phase.get_adjustment()->get_value ();

	if (step_phase > 0)
	    sr->setup_step_response ((double)step_phase * 1e-3, 0.);
	else
	    sr->setup_step_response (0., (double)step_amp * 1e-6);

	sr->set_scope (scope_pA1, scope_pA2);
	sr->set_blcklen (scope_len-1);

	Glib::Timer timer;
	timer.start();

	m_plot.replot();
	timer.stop();
   
	fps_.stop();
	double time= fps_.elapsed();
	fps_.start();
	sprintf(tmp,"%.1f fps",1/time);
	l_fps.set_text(tmp);
	print_coords(mx_,my_);
	return 1;
    }

    void setup_signal_chooser (int si, const gchar *list[], Gtk::ComboBoxText *m_ComboBoxText, int pos)
	{
	    for (int i=0; list[i]; ++i)
		m_ComboBoxText->append_text (list[i]);

	    switch (si){
	    case 1: m_ComboBoxText->signal_changed().connect(sigc::mem_fun(*this, &PlotSRSignal::on_combo_position_S1)); break;
	    case 2: m_ComboBoxText->signal_changed().connect(sigc::mem_fun(*this, &PlotSRSignal::on_combo_position_S2)); break;
	    }
	    m_ComboBoxText->set_active_text (list[pos]);
	}

    void on_combo_position_S1 ()
	{
	    Glib::ustring text = m_ComboBoxText_S1.get_active_text();
	    if(!(text.empty())){
		for (int i=0; signal_name[i]; ++i)
		    if (strcmp (signal_name[i], text.c_str()) == 0) scope_s1 = scope_pA1 = i, g_print ("S1[%d]: %s\n", i, text.c_str() );
	    }
	} 

    void on_combo_position_S2 ()
	{
	    Glib::ustring text = m_ComboBoxText_S2.get_active_text();
	    if(!(text.empty())){
		for (int i=0; signal_name[i]; ++i)
		    if (strcmp (signal_name[i], text.c_str()) == 0) scope_s2 = scope_pA2 = i, g_print ("S2[%d]: %s\n", i, text.c_str() );
	    }
	} 

    void on_scale_toggled(PlotMM::PlotAxisID id,const Gtk::CheckButton *chk) 
	{
	    m_plot.scale(id)->set_enabled(chk->get_active());
	    m_plot.label(id)->set_enabled(chk->get_active());
	}

    void on_auto_toggled(PlotMM::PlotAxisID id,const Gtk::CheckButton *chk) 
	{
	    m_plot.scale(id)->set_autoscale(chk->get_active());
	}

    void on_plot_mouse_press(int x,int y, GdkEventButton *ev)
	{
	    if (ev->button>0 && ev->button<4) button_[ev->button-1]= true;
	    print_coords(mx_=x,my_=y);

    
	    if ((ev->button==1)) {  // zoom
		if (ev->state == 0x11){ // Shift -- S1
		    g_print ("pB1 pre S1 Shift zoom: %g, %g, %g, %g\n", S1_scale[0],  S1_scale[1],  S1_scale[2],  S1_scale[3]);
		    S1_scale[2] = (S1_scale[0] + S1_scale[1])/2.;
		    S1_scale[3] = S1_scale[0] - S1_scale[1];
		    S1_scale[0] = S1_scale[2] + S1_scale[3]/4.;
		    S1_scale[1] = S1_scale[2] - S1_scale[3]/4.;
		    g_print ("pB1 post S1 Shift zoom: %g, %g, %g, %g\n", S1_scale[0],  S1_scale[1],  S1_scale[2],  S1_scale[3]);
		    m_plot.scale(PlotMM::AXIS_LEFT)->set_autoscale(false);
		    m_plot.scale(PlotMM::AXIS_LEFT)->set_range(S1_scale[1], S1_scale[0]);
		} else if (ev->state == 0x14){ // Ctrl -- S2
		    S2_scale[2] = (S2_scale[0] + S2_scale[1])/2.;
		    S2_scale[3] = S2_scale[0] - S2_scale[1];
		    S2_scale[0] = S2_scale[2] + S2_scale[3]/4.;
		    S2_scale[1] = S2_scale[2] - S2_scale[3]/4.;
		    m_plot.scale(PlotMM::AXIS_RIGHT)->set_autoscale(false);
		    m_plot.scale(PlotMM::AXIS_RIGHT)->set_range(S2_scale[1], S2_scale[0]);
		} else {
		    m_plot.scale(PlotMM::AXIS_BOTTOM)->set_autoscale(false);
		    m_plot.scale(PlotMM::AXIS_LEFT)->set_autoscale(false);
		    zoomRect_.set_rect(x,y,0,0);
		    m_plot.set_selection(zoomRect_);
		    m_plot.enable_selection();
		}
		g_print ("pB1: %x\n", ev->state);
	    } else if ((ev->button==3)) {  // unzoom
		if (ev->state == 0x11){ // Shift -- S1
		    g_print ("pB1 pre S1 Shift unzoom: %g, %g, %g, %g\n", S1_scale[0],  S1_scale[1],  S1_scale[2],  S1_scale[3]);
		    S1_scale[2] = (S1_scale[0] + S1_scale[1])/2.;
		    S1_scale[3] = S1_scale[0] - S1_scale[1];
		    S1_scale[0] = S1_scale[2] + S1_scale[3];
		    S1_scale[1] = S1_scale[2] - S1_scale[3];
		    g_print ("pB1 post S1 Shift unzoom: %g, %g, %g, %g\n", S1_scale[0],  S1_scale[1],  S1_scale[2],  S1_scale[3]);
		    m_plot.scale(PlotMM::AXIS_LEFT)->set_autoscale(false);
		    m_plot.scale(PlotMM::AXIS_LEFT)->set_range(S1_scale[1], S1_scale[0]);
		} else if (ev->state == 0x14){ // Ctrl -- S2
		    S2_scale[2] = (S2_scale[0] + S2_scale[1])/2.;
		    S2_scale[3] = S2_scale[0] - S2_scale[1];
		    S2_scale[0] = S2_scale[2] + S2_scale[3];
		    S2_scale[1] = S2_scale[2] - S2_scale[3];
		    m_plot.scale(PlotMM::AXIS_RIGHT)->set_autoscale(false);
		    m_plot.scale(PlotMM::AXIS_RIGHT)->set_range(S2_scale[1], S2_scale[0]);
		} else {
		    m_plot.scale(PlotMM::AXIS_BOTTOM)->set_autoscale(true);
		    m_plot.scale(PlotMM::AXIS_LEFT)->set_autoscale(true);
		}
		g_print ("pB3: %x\n", ev->state);
	    } else if ((ev->button==4)) {  // manual Yscale Y-S1
		g_print ("pB4: %x\n", ev->state);
	    } else if ((ev->button==2)) {  // manual Yscale Y-S1
		g_print ("pB2: %x\n", ev->state);
	    } else if ((ev->button==5)) {  // manual Yscale Y-S1
		g_print ("pB5: %x\n", ev->state);
	    }
	    m_plot.replot();
	}

    void on_plot_mouse_release(int x,int y, GdkEventButton *ev)
	{
	    if ((ev->button==4)) {  // manual Yscale Y-S1
		g_print ("rB4: %x\n", ev->state);
	    } else if ((ev->button==2)) {  // manual Yscale Y-S1
		g_print ("rB2: %x\n", ev->state);
	    } else if ((ev->button==5)) {  // manual Yscale Y-S1
		g_print ("rB5: %x\n", ev->state);
	    }

	    if (ev->button>0 && ev->button<4) button_[ev->button-1]= false;
	    print_coords(mx_=x,my_=y);

	    if ((ev->button==1)) {
		double x0,y0,x1,y1;
		int ix0,iy0,ix1,iy1;
		zoomRect_= m_plot.get_selection();
		ix0= zoomRect_.get_x_min(); 
		ix1= zoomRect_.get_x_max();
		iy0= zoomRect_.get_y_min(); 
		iy1= zoomRect_.get_y_max();
		x0= m_plot.scale(PlotMM::AXIS_BOTTOM)->scale_map().inv_transform(ix0);
		x1= m_plot.scale(PlotMM::AXIS_BOTTOM)->scale_map().inv_transform(ix1);
		y0= m_plot.scale(PlotMM::AXIS_LEFT)->scale_map().inv_transform(iy1);
		y1= m_plot.scale(PlotMM::AXIS_LEFT)->scale_map().inv_transform(iy0);
		m_plot.disable_selection();
		if (zoomRect_.get_width()==0 && zoomRect_.get_height()==0)
		    return;
		m_plot.scale(PlotMM::AXIS_BOTTOM)->set_range(x0,x1);
		m_plot.scale(PlotMM::AXIS_LEFT)->set_range(y0,y1);
		m_plot.replot();
	    }
	}

    void on_plot_mouse_move(int x,int y, GdkEventMotion *ev)
	{
	    print_coords(mx_=x,my_=y);
	    zoomRect_.set_destination(x,y);
	    m_plot.set_selection(zoomRect_);
	}

    void print_coords(int x, int y)
	{
	    char tmp[1000];
	    sprintf(tmp,"(%d,%d): b:%12.5f; t:%12.5f; l:%12.5f; r:%12.5f; %c%c%c",x,y,
		    m_plot.scale(PlotMM::AXIS_BOTTOM)->scale_map().inv_transform(x),
		    m_plot.scale(PlotMM::AXIS_TOP)->scale_map().inv_transform(x),
		    m_plot.scale(PlotMM::AXIS_LEFT)->scale_map().inv_transform(y),
		    m_plot.scale(PlotMM::AXIS_RIGHT)->scale_map().inv_transform(y),
		    button_[0]?'*':'O',button_[1]?'*':'O',button_[2]?'*':'O');
	    m_sb.pop();
	    if (x>-1000&&y>-1000)
		m_sb.push(tmp);
	}
 
protected:
    bool button_[3];
    int mx_,my_;
    PlotMM::Rectangle zoomRect_;
    // Child widgets
    Gtk::Label l_fps;
    Gtk::CheckButton m_chk_l;
    Gtk::CheckButton m_chk_r;
    Gtk::CheckButton m_chk_t;
    Gtk::CheckButton m_chk_b;
    Gtk::CheckButton m_chk_run;
    Gtk::CheckButton m_chk_trigger;
    Gtk::CheckButton m_chk_fft;
    Gtk::CheckButton m_chk_S1_auto;
    Gtk::CheckButton m_chk_S2_auto;
    Gtk::HScale m_HScale_N;
    Gtk::HScale m_HScale_Lv;
    Gtk::ComboBoxText m_ComboBoxText_S1;
    Gtk::ComboBoxText m_ComboBoxText_S2;
    Gtk::HScale m_HScale_s_amp;
    Gtk::HScale m_HScale_s_phase;
    Gtk::VBox m_box0;
    Gtk::HBox m_box1;
    Gtk::VBox m_box2;
    Gtk::VBox m_box3; //empty box

    Gtk::Button m_button1, m_button2;
    Gtk::Statusbar m_sb;

//    Glib::RefPtr<PlotMM::ErrorCurve> myCurve0;
    Glib::RefPtr<PlotMM::Curve> myCurve1;
    Glib::RefPtr<PlotMM::Curve> myCurve2;
    Glib::RefPtr<PlotMM::Curve> myCurve1x;
    Glib::RefPtr<PlotMM::Curve> myCurve2x;

    PlotMM::Plot m_plot;
    Glib::Timer fps_;
    int loop;
    int cs;
    double S1_scale[4];
    double S2_scale[4];

    sranger_common_hwi_dev* sr;
    PAC_control pll;
};

void PlotSRSignal::setup_scope(){
	gchar tmp[1000];

	timer_intervall = 1000/scope_fps;

	m_plot.title()->set_text("PAC/PLL/Gxsm Scope");
	m_plot.title()->set_enabled(true);
	m_plot.label(PlotMM::AXIS_TOP)->set_text("top axis");

	sr->set_scope (scope_pA1, scope_pA2);
	sr->set_blcklen (scope_len-1);
 
	m_chk_trigger.set_active(scope_trigger);
	m_chk_fft.set_active(0);

	sprintf(tmp,"Time [ms] (# %d, step: %d, %d fps, %s %d)",
		scope_len, scope_inc, scope_fps, scope_trigger? "Trigger@":"Trigger=Off ", scope_level);
	m_plot.label(PlotMM::AXIS_BOTTOM)->set_text(tmp);
//	    (0..3: F64[0..3], 4: Amp_est, 5: Phase, 6: SineOut0, 7: In Filt
	sprintf(tmp,"blue: Signal1 [%d: %s]",scope_s1, signal_name[scope_s1>=0 && scope_s1 < USER_ADDRESS? scope_s1 : USER_ADDRESS]);
	scope_s1 = scope_s1>=0 && scope_s1 < USER_ADDRESS? scope_s1 : USER_ADDRESS;
	m_plot.label(PlotMM::AXIS_LEFT)->set_text(tmp);
	sprintf(tmp,"red: Signal2 [%d: %s]",scope_s2, signal_name[scope_s2>=0 && scope_s2 < USER_ADDRESS? scope_s2 : USER_ADDRESS]);
	scope_s2 = scope_s2>=0 && scope_s2 < USER_ADDRESS? scope_s2 : USER_ADDRESS;
	m_plot.label(PlotMM::AXIS_RIGHT)->set_text(tmp);

	/* create some named curves with different colors and symbols */
	myCurve1= Glib::RefPtr<PlotMM::Curve>(new PlotMM::Curve("Signal 1"));
	myCurve2= Glib::RefPtr<PlotMM::Curve>(new PlotMM::Curve("Signal 2"));
	myCurve1x= Glib::RefPtr<PlotMM::Curve>(new PlotMM::Curve("Signal 1x"));
	myCurve2x= Glib::RefPtr<PlotMM::Curve>(new PlotMM::Curve("Signal 2x"));
	myCurve1->paint()->set_pen_color(Gdk::Color("blue"));
	myCurve1x->paint()->set_pen_color(Gdk::Color("purple"));
	myCurve2->paint()->set_pen_color(Gdk::Color("red"));
	myCurve2x->paint()->set_pen_color(Gdk::Color("yellow"));
	m_plot.add_curve(myCurve1,PlotMM::AXIS_BOTTOM,PlotMM::AXIS_LEFT);
	m_plot.add_curve(myCurve1x,PlotMM::AXIS_BOTTOM,PlotMM::AXIS_LEFT);
	m_plot.add_curve(myCurve2,PlotMM::AXIS_BOTTOM,PlotMM::AXIS_RIGHT);
	m_plot.add_curve(myCurve2x,PlotMM::AXIS_BOTTOM,PlotMM::AXIS_RIGHT);
    
	m_chk_run.set_active(true);

	g_print ("Timeout setup.\n");

#if (GTKMM_MAJOR_VERSION == 2 && GTKMM_MINOR_VERSION >= 4)
	Glib::signal_timeout().connect(sigc::mem_fun(*this, &PlotSRSignal::timer_callback_scope),
				       timer_intervall,Glib::PRIORITY_DEFAULT_IDLE);
#else
	Glib::signal_timeout().connect(SigC::slot(*this, &PlotSRSignal::timer_callback_scope),
				       timer_intervall,Glib::PRIORITY_DEFAULT_IDLE);
#endif
}

void PlotSRSignal::setup_tune(){
	gchar tmp[1000];

	timer_intervall = tune_int_ms;

	m_plot.title()->set_text("PAC/PLL Tuning Scope");
	m_plot.title()->set_enabled(true);
	m_plot.label(PlotMM::AXIS_TOP)->set_text("top axis");

	sprintf(tmp,"Frequency [Hz] (Tune @Fc= %d Hz, span= %d Hz, step= %d mHz, int= %d ms)",
		tune_fc, tune_span, tune_res_mhz, tune_int_ms);
	m_plot.label(PlotMM::AXIS_BOTTOM)->set_text(tmp); 
	m_plot.label(PlotMM::AXIS_LEFT)->set_text("blue: Amplitude [mV]");
	m_plot.label(PlotMM::AXIS_RIGHT)->set_text("red: Phase [deg]");
	
	/* create some named curves with different colors and symbols */
	myCurve1= Glib::RefPtr<PlotMM::Curve>(new PlotMM::Curve("Signal 1"));
	myCurve2= Glib::RefPtr<PlotMM::Curve>(new PlotMM::Curve("Signal 2"));
	myCurve1->paint()->set_pen_color(Gdk::Color("blue"));
	m_plot.add_curve(myCurve1,PlotMM::AXIS_BOTTOM,PlotMM::AXIS_LEFT);
	m_plot.add_curve(myCurve2,PlotMM::AXIS_BOTTOM,PlotMM::AXIS_RIGHT);
	myCurve2->paint()->set_pen_color(Gdk::Color("red"));
    
	m_chk_run.set_active(true);
#if (GTKMM_MAJOR_VERSION == 2 && GTKMM_MINOR_VERSION >= 4)
	Glib::signal_timeout().connect(sigc::mem_fun(*this, &PlotSRSignal::timer_callback_tune),
				       timer_intervall,Glib::PRIORITY_DEFAULT_IDLE);
#else
	Glib::signal_timeout().connect(SigC::slot(*this, &PlotSRSignal::timer_callback_tune),
				       timer_intervall,Glib::PRIORITY_DEFAULT_IDLE);
#endif
}

void PlotSRSignal::setup_stepresponse(){
	gchar tmp[1000];

	timer_intervall = 2*scope_len/75;

	m_plot.title()->set_text("PAC/PLL Controller Closed-Loop Step Response Measurement");
	m_plot.title()->set_enabled(true);
	m_plot.label(PlotMM::AXIS_TOP)->set_text("top axis");

	sprintf(tmp,"Time [ms] (# %d (%g ms), step amp: %d uV, phase: %d mDeg)",
		scope_len, scope_len/150., step_amp, step_phase);
	m_plot.label(PlotMM::AXIS_BOTTOM)->set_text(tmp); 

	if (step_phase > 0){
	    m_plot.title()->set_text("PAC/PLL Controller Closed-Loop Step Response Measurement - Phase");
	    sr->setup_step_response ((double)step_phase * 1e-3, 0.);
	    scope_s1 = 1;
	    scope_s2 = 0;
	} else {
	    m_plot.title()->set_text("PAC/PLL Controller Closed-Loop Step Response Measurement - Amplitude");
	    sr->setup_step_response (0., (double)step_amp * 1e-6);
	    scope_s1 = 2;
	    scope_s2 = 3;
	}
	m_plot.title()->set_enabled(true);
	m_plot.label(PlotMM::AXIS_TOP)->set_text("top axis");

	sr->set_scope (scope_pA1, scope_pA2);
	sr->set_blcklen (scope_len-1);

	sprintf(tmp,"blue: Signal1 [%d: %s]",scope_s1, signal_name[scope_s1>=0 && scope_s1<8? scope_s1:8]);
	scope_s1 = scope_s1>=0 && scope_s1<8? scope_s1:8;
	m_plot.label(PlotMM::AXIS_LEFT)->set_text(tmp);
	sprintf(tmp,"red: Signal2 [%d: %s]",scope_s2, signal_name[scope_s2>=0 && scope_s2<8? scope_s2:8]);
	scope_s2 = scope_s2>=0 && scope_s2<8? scope_s2:8;
	m_plot.label(PlotMM::AXIS_RIGHT)->set_text(tmp);

	/* create some named curves with different colors and symbols */
	myCurve1= Glib::RefPtr<PlotMM::Curve>(new PlotMM::Curve("Signal 1"));
	myCurve2= Glib::RefPtr<PlotMM::Curve>(new PlotMM::Curve("Signal 2"));
	myCurve1->paint()->set_pen_color(Gdk::Color("blue"));
	m_plot.add_curve(myCurve1,PlotMM::AXIS_BOTTOM,PlotMM::AXIS_LEFT);
	m_plot.add_curve(myCurve2,PlotMM::AXIS_BOTTOM,PlotMM::AXIS_RIGHT);
	myCurve2->paint()->set_pen_color(Gdk::Color("red"));
    
	m_chk_run.set_active(true);
#if (GTKMM_MAJOR_VERSION == 2 && GTKMM_MINOR_VERSION >= 4)
	Glib::signal_timeout().connect(sigc::mem_fun(*this, &PlotSRSignal::timer_callback_step),
				       timer_intervall,Glib::PRIORITY_DEFAULT_IDLE);
#else
	Glib::signal_timeout().connect(SigC::slot(*this, &PlotSRSignal::timer_callback_step),
				       timer_intervall,Glib::PRIORITY_DEFAULT_IDLE);
#endif

}


PlotSRSignal::PlotSRSignal() :
    mx_(-1000),my_(-1000),
    l_fps("",Gtk::ALIGN_RIGHT),
    m_chk_l("Left"),
    m_chk_r("Right"),
    m_chk_t("Top"),
    m_chk_b("Bottom"),
    m_chk_run("Run/Stop"),
    m_chk_trigger("Trigger On/Off"),
    m_chk_fft("FFT"),
    m_chk_S1_auto("S1 auto"),
    m_chk_S2_auto("S2 auto"),
    m_HScale_N(100., 999999., 100.),
    m_HScale_Lv(-100., 100., 0.01),
    m_HScale_s_amp(0., 1e6, 100.),
    m_HScale_s_phase(0., 15000., 100.),
    m_ComboBoxText_S1(),
    m_ComboBoxText_S2(),
    m_box0(/*homogeneous*/false, /*spacing*/5), 
    m_box1(false, 5), m_box2(false, 5), m_box3(false, 5),
    m_button1("Dialog"), m_button2("Quit"), 
    m_sb(), 
    m_plot(),
    loop(0)
{
//    sr->magic_data.version;
//    sr->magic_data.year;
//    sr->magic_data.mmdd;

    set_title("PACscope " VERSION);

    S1_scale[0] = 1.;
    S1_scale[1] = -1.;
    S1_scale[2] = 0.;
    S2_scale[0] = 1.;
    S2_scale[1] = -1.;
    S2_scale[2] = 0.;
    sr = new sranger_mk3_hwi_dev();
    if (sr->get_mark_id() != 3){
	delete sr;
	sr = new sranger_mk2_hwi_dev();
	if (sr->get_mark_id() != 2){
	    g_print ("Con not identify SignalRanger MK3 or MK2 with suitable DSP code running.\nMake sure it's connected and the proper DSP code is flashed and running.\nByBy\n");
	    exit (0);
	}
	g_print ("DSP MK2 detected -- only recorder/scope mode, forcing.\n");
	scope = TRUE;
	step  = tune = FALSE; 
    }

    scope_pA1   = scope_s1;
    scope_pA2   = scope_s2;
    if (scope_s1 < 0) scope_s1 = USER_ADDRESS;
    if (scope_s2 < 0) scope_s2 = USER_ADDRESS;

    pll.Signal1   = g_new (double, PAC_BLCKLEN); 
    pll.Signal1x  = g_new (double, PAC_BLCKLEN); 
    pll.Signal2   = g_new (double, PAC_BLCKLEN); 
    pll.Signal2x  = g_new (double, PAC_BLCKLEN); 
    pll.tmp_array = g_new (gint32, 2*PAC_BLCKLEN); 
    pll.x_array   = g_new (double, PAC_BLCKLEN); 
    pll.x_array_x  = g_new (double, PAC_BLCKLEN); 

    sr->read_pll_symbols ();
    sr->read_pll (pll, PLL_ALL);
    sr->read_pll (pll, PLL_READINGS);

    
    m_HScale_N.get_adjustment()->set_value ((double)scope_len);
    m_HScale_N.set_digits(0);
    m_HScale_N.set_value_pos(Gtk::POS_TOP);
    m_HScale_N.set_draw_value();
    m_HScale_N.set_size_request(200, 30);

    m_HScale_Lv.get_adjustment()->set_value ((double)0.);
    m_HScale_Lv.set_digits(3);
    m_HScale_Lv.set_value_pos(Gtk::POS_TOP);
    m_HScale_Lv.set_draw_value();
    m_HScale_Lv.set_size_request(200, 30);

    m_HScale_s_amp.get_adjustment()->set_value ((double)step_amp);
    m_HScale_s_amp.set_digits(0);
    m_HScale_s_amp.set_value_pos(Gtk::POS_TOP);
    m_HScale_s_amp.set_draw_value();
    m_HScale_s_amp.set_size_request(200, 30);

    m_HScale_s_phase.get_adjustment()->set_value ((double)step_phase);
    m_HScale_s_phase.set_digits(0);
    m_HScale_s_phase.set_value_pos(Gtk::POS_TOP);
    m_HScale_s_phase.set_draw_value();
    m_HScale_s_phase.set_size_request(200, 30);

    fps_.start();
    button_[0]= button_[1]= button_[2]= false;
    // box2
#if (GTKMM_MAJOR_VERSION == 2 && GTKMM_MINOR_VERSION >= 4)
    m_button2.signal_clicked().connect(sigc::mem_fun(*this, &Gtk::Widget::hide));
#else
    m_button2.signal_clicked().connect(SigC::slot(*this, &Gtk::Widget::hide));
#endif
    m_box3.pack_start(m_chk_t, Gtk::PACK_SHRINK,5);
    m_box3.pack_start(m_chk_l, Gtk::PACK_SHRINK,5);
    m_box3.pack_start(m_chk_r, Gtk::PACK_SHRINK,5);
    m_box3.pack_start(m_chk_b, Gtk::PACK_SHRINK,5);
    m_box3.pack_start(l_fps, Gtk::PACK_SHRINK,5);
    m_box2.pack_start(m_box3, Gtk::PACK_EXPAND_WIDGET, /*padding*/5);
    //m_box2.pack_start(m_button1, Gtk::PACK_SHRINK, 5);
    m_box2.pack_start(m_chk_run, Gtk::PACK_SHRINK, 5);
    if (scope){
	m_box2.pack_start(m_chk_trigger, Gtk::PACK_SHRINK, 5);
	m_box2.pack_start(m_chk_fft, Gtk::PACK_SHRINK, 5);
	m_box2.pack_start(m_HScale_Lv, Gtk::PACK_SHRINK, 5);
    }
    m_box2.pack_start(m_chk_S1_auto, Gtk::PACK_SHRINK, 5);
    m_box2.pack_start(m_chk_S2_auto, Gtk::PACK_SHRINK, 5);

    m_box2.pack_start(m_HScale_N, Gtk::PACK_SHRINK, 5);
    if (step & step_amp > 0)
	m_box2.pack_start(m_HScale_s_amp, Gtk::PACK_SHRINK, 5);
    if (step & step_phase > 0)
	m_box2.pack_start(m_HScale_s_phase, Gtk::PACK_SHRINK, 5);

    if (scope){
	setup_signal_chooser (1, signal_name, &m_ComboBoxText_S1, scope_s1);
	setup_signal_chooser (2, signal_name, &m_ComboBoxText_S2, scope_s2);
	m_box2.pack_start(m_ComboBoxText_S1, Gtk::PACK_SHRINK, 5);
	m_box2.pack_start(m_ComboBoxText_S2, Gtk::PACK_SHRINK, 5);
    }


    // quit
    m_box2.pack_start(m_button2, Gtk::PACK_SHRINK, 5);

    // box1
    m_plot.set_size_request(500, 300);
    m_box1.pack_start(m_plot, Gtk::PACK_EXPAND_WIDGET, 5);
    m_box1.pack_start(m_box2, Gtk::PACK_SHRINK, 5);
    
    // box0
    m_box0.pack_start(m_box1, Gtk::PACK_EXPAND_WIDGET, 5);
    m_box0.pack_start(m_sb, Gtk::PACK_SHRINK, 5);
  
    set_border_width(0);
    add(m_box0);
    show_all();

#if (GTKMM_MAJOR_VERSION == 2 && GTKMM_MINOR_VERSION >= 4)
    m_plot.signal_plot_mouse_press().
	connect(sigc::mem_fun(*this,&PlotSRSignal::on_plot_mouse_press));
    m_plot.signal_plot_mouse_release().
	connect(sigc::mem_fun(*this,&PlotSRSignal::on_plot_mouse_release));
    m_plot.signal_plot_mouse_move().
	connect(sigc::mem_fun(*this,&PlotSRSignal::on_plot_mouse_move));
    m_button2.signal_clicked().connect(sigc::mem_fun(*this, &Gtk::Widget::hide));
#else
    m_plot.signal_plot_mouse_press().
	connect(SigC::slot(*this,&PlotSRSignal::on_plot_mouse_press));
    m_plot.signal_plot_mouse_release().
	connect(SigC::slot(*this,&PlotSRSignal::on_plot_mouse_release));
    m_plot.signal_plot_mouse_move().
	connect(SigC::slot(*this,&PlotSRSignal::on_plot_mouse_move));
    m_button2.signal_clicked().connect(SigC::slot(*this, &Gtk::Widget::hide));
#endif

#if (GTKMM_MAJOR_VERSION == 2 && GTKMM_MINOR_VERSION >= 4)
#define CHECKBOX_SCALE_HELPER(AXIS,CHECKBOX)				\
    m_plot.scale(AXIS)->signal_enabled.connect(sigc::mem_fun(CHECKBOX,&Gtk::CheckButton::set_active)); \
    CHECKBOX.signal_toggled().connect(sigc::bind(sigc::mem_fun(*this,&PlotSRSignal::on_scale_toggled),AXIS,&CHECKBOX)); \
    m_plot.scale(AXIS)->set_enabled(true)
#else
#define CHECKBOX_SCALE_HELPER(AXIS,CHECKBOX)				\
    m_plot.scale(AXIS)->signal_enabled.connect(SigC::slot(CHECKBOX,&Gtk::CheckButton::set_active)); \
    CHECKBOX.signal_toggled().connect(SigC::bind(SigC::slot(*this,&PlotSRSignal::on_scale_toggled),AXIS,&CHECKBOX)); \
    m_plot.scale(AXIS)->set_enabled(true)
#endif

    CHECKBOX_SCALE_HELPER(PlotMM::AXIS_TOP,m_chk_t);
    CHECKBOX_SCALE_HELPER(PlotMM::AXIS_BOTTOM,m_chk_b);
    CHECKBOX_SCALE_HELPER(PlotMM::AXIS_LEFT,m_chk_l);
    CHECKBOX_SCALE_HELPER(PlotMM::AXIS_RIGHT,m_chk_r);
#undef CHECKBOX_SCALE_HELPER

#if (GTKMM_MAJOR_VERSION == 2 && GTKMM_MINOR_VERSION >= 4)
#define CHECKBOX_SCALE_HELPER(AXIS,CHECKBOX)				\
    m_plot.scale(AXIS)->signal_enabled.connect(sigc::mem_fun(CHECKBOX,&Gtk::CheckButton::set_active)); \
    CHECKBOX.signal_toggled().connect(sigc::bind(sigc::mem_fun(*this,&PlotSRSignal::on_auto_toggled),AXIS,&CHECKBOX));
#else
#define CHECKBOX_SCALE_HELPER(AXIS,CHECKBOX)				\
    m_plot.scale(AXIS)->signal_enabled.connect(SigC::slot(CHECKBOX,&Gtk::CheckButton::set_active)); \
    CHECKBOX.signal_toggled().connect(SigC::bind(SigC::slot(*this,&PlotSRSignal::on_auto_toggled),AXIS,&CHECKBOX));
#endif

    m_chk_S1_auto.set_active (TRUE);
    m_chk_S2_auto.set_active (TRUE);
    CHECKBOX_SCALE_HELPER(PlotMM::AXIS_LEFT,m_chk_S1_auto);
    CHECKBOX_SCALE_HELPER(PlotMM::AXIS_RIGHT,m_chk_S2_auto);
#undef CHECKBOX_SCALE_HELPER

    /* set some axes to linear and others to logarithmic scale */
    m_plot.scale(PlotMM::AXIS_BOTTOM)->set_range(-10,1000,false);
//  m_plot.scale(PlotMM::AXIS_TOP)->set_range(10,1000,true);
    if (scope_ymin1 == -999999 && scope_ymax1 == -999999){
	m_plot.scale(PlotMM::AXIS_LEFT)->set_range(-100.,100.,false);
	m_plot.scale(PlotMM::AXIS_LEFT)->set_autoscale(true);
    } else {
	m_plot.scale(PlotMM::AXIS_LEFT)->set_range(scope_ymin1,scope_ymax1, false);
    }
    if (scope_ymin2 == -999999 && scope_ymax2 == -999999){
	m_plot.scale(PlotMM::AXIS_RIGHT)->set_range(-180., 180.,false);
	m_plot.scale(PlotMM::AXIS_RIGHT)->set_autoscale(true);
    } else {
	m_plot.scale(PlotMM::AXIS_RIGHT)->set_range(scope_ymin2, scope_ymax2, false);
    }
    /* allow for autoscaling on all axes */
//  m_plot.scale(PlotMM::AXIS_TOP)->set_autoscale(true);
    m_plot.scale(PlotMM::AXIS_BOTTOM)->set_autoscale(true);


    g_print ("GUI build, setting mode.\n");

    /* set a plot title and some axis labels */
    setup_mode ();

    g_print ("running.\n");
}


PlotSRSignal::~PlotSRSignal(){}


int scalediv(int argc, char** argv)
{
    int i,k;
    PlotMM::ScaleDiv sd;

    sd.rebuild(0.0064, 1012, 10, 10, true, 0.0);

    k=0;
    for (i=0;i<sd.maj_count();i++) {
	while(k < sd.min_count()) {
	    if (sd.min_mark(k) < sd.maj_mark(i)) {
		std::cout << " - " << sd.min_mark(k) << "\n";
		k++;
	    } else break;
	}
	std::cout << "-- " << sd.maj_mark(i) << "\n";
    }
    while(k < sd.min_count()) {
	std::cout << " - " << sd.min_mark(k) << "\n";
	k++;
    }
    return 0;
}

int plot(int argc, char** argv) 
{
    Gtk::Main main_instance (argc,argv);
    PlotSRSignal plot;
    Gtk::Main::run(plot);
    return 0;
}


int main(int argc, char** argv)
{
    GError *error = NULL;

    GOptionContext *context = g_option_context_new ("PACscope " VERSION " - options\n NOTE: ALL NUMBERS MUST BE INTEGER.");

    g_option_context_add_main_entries (context, entries, NULL);
    g_option_context_add_group (context, gtk_get_option_group (TRUE));
    g_option_context_parse (context, &argc, &argv, &error);

    std::cout << "Looking for device >" << sr_device << "<\n";

    // scalediv(argc,argv);
    plot(argc,argv);

    return 0;
}

