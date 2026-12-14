/**************************************
 * GUI for ALERT monitoring
 * 
 * @author ftouchte
 * @date Jan 14, 2025
 * **********************************/

#include "gui.h"
#include "fAxis.h"
#include "fCanvas.h"
#include "fColorPalette.h"
#include "AhdcMapping.h"
#include "f3Dutils.h"

#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <functional>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <set>
#include <unordered_set>
#include <sstream>
#include <iomanip>

#include "TString.h"
#include "TCanvas.h"

/** Constructor */
Window::Window() :
	// Initialisation // Take of the order of declaration
	VBox_main(Gtk::Orientation::VERTICAL),
	VBox_header(Gtk::Orientation::VERTICAL,10),
	VBox_body(Gtk::Orientation::VERTICAL,10),
	VBox_footer(Gtk::Orientation::VERTICAL,10),
	HBox_eventViewer(Gtk::Orientation::HORIZONTAL,10),
	HBox_histograms(Gtk::Orientation::HORIZONTAL,10),
	HPaned_eventViewer(Gtk::Orientation::HORIZONTAL),
	HBox_3Dview(Gtk::Orientation::HORIZONTAL,10),
	VBox_3Dview_settings(Gtk::Orientation::VERTICAL,10),
	// 3D view settings
	Adjustment_alpha(Gtk::Adjustment::create(0.45*M_PI, 0.0, 2*M_PI, 0.01, 0.0, 0.0)),
	Adjustment_beta(Gtk::Adjustment::create(0.1*M_PI, 0.0, 2*M_PI, 0.01, 0.0, 0.0)),
	Adjustment_gamma(Gtk::Adjustment::create(0.1*M_PI, 0.0, 2*M_PI, 0.01, 0.0, 0.0)),
	Scale_alpha(Adjustment_alpha, Gtk::Orientation::HORIZONTAL),
	Scale_beta(Adjustment_beta, Gtk::Orientation::HORIZONTAL),
	Scale_gamma(Adjustment_gamma, Gtk::Orientation::HORIZONTAL),
	// Footer
	HBox_footer(Gtk::Orientation::HORIZONTAL,10),
	HBox_info(Gtk::Orientation::HORIZONTAL,15),
	// Decoding parameters	
	ADC_LIMIT(10000),
	NumberOfBins(27),
	samplingTime(48.0), // set at 50.0 if you want use measure in terms of bins
	amplitudeFractionCFA(0.5),
	binDelayCFD(5),
	fractionCFD(0.3),
	// Value, lower, upper, step_increment, page_increment, page_size
	Adjustment_cut_amplitude_min(Gtk::Adjustment::create(0.0, 0.0, ADC_LIMIT, 1, 0.0, 0.0)),
	Adjustment_cut_amplitude_max(Gtk::Adjustment::create(ADC_LIMIT, 0.0, ADC_LIMIT, 1, 0.0, 0.0)),
	Adjustment_cut_adcOffset_min(Gtk::Adjustment::create(120, 0.0, 1000, 1, 0.0, 0.0)),
	Adjustment_cut_adcOffset_max(Gtk::Adjustment::create(350, 0.0, 1000, 1, 0.0, 0.0)),
	Adjustment_cut_baselineConstant_min(Gtk::Adjustment::create(0.0, 0.0, 1000, 1, 0.0, 0.0)),
	Adjustment_cut_baselineConstant_max(Gtk::Adjustment::create(1000, 0.0, 1000, 1, 0.0, 0.0)),
	Adjustment_cut_baselineSlope_min(Gtk::Adjustment::create(-150, -150, 1000, 1, 0.0, 0.0)),
	Adjustment_cut_baselineSlope_max(Gtk::Adjustment::create(1000, -150, 1000, 1, 0.0, 0.0)),
	Adjustment_cut_leadingEdgeTime_min(Gtk::Adjustment::create(0.0, 0.0, samplingTime*(NumberOfBins-1), 1, 0.0, 0.0)),
	Adjustment_cut_leadingEdgeTime_max(Gtk::Adjustment::create(samplingTime*(NumberOfBins-1), 0.0, samplingTime*(NumberOfBins-1), 1, 0.0, 0.0)),
	Adjustment_cut_calibratedTime_min(Gtk::Adjustment::create(0.0, -100.0, 500, 1, 0.0, 0.0)),
	Adjustment_cut_calibratedTime_max(Gtk::Adjustment::create(340.0, -100.0, 500, 1, 0.0, 0.0)),
	Adjustment_cut_timeOverThreshold_min(Gtk::Adjustment::create(0.0, 0.0, samplingTime*(NumberOfBins-1), 1, 0.0, 0.0)),
	Adjustment_cut_timeOverThreshold_max(Gtk::Adjustment::create(samplingTime*(NumberOfBins-1), 0.0, samplingTime*(NumberOfBins-1), 1, 0.0, 0.0)),
	Adjustment_cut_timeMax_min(Gtk::Adjustment::create(0.0, 0.0, samplingTime*(NumberOfBins-1), 1, 0.0, 0.0)),
	Adjustment_cut_timeMax_max(Gtk::Adjustment::create(samplingTime*(NumberOfBins-1), 0.0, samplingTime*(NumberOfBins-1), 1, 0.0, 0.0)),
	Adjustment_zpos(Gtk::Adjustment::create(-188, -188, 162.5, 1.0, 0.0, 0.0)),
	Scale_cut_amplitude_min(Adjustment_cut_amplitude_min, Gtk::Orientation::HORIZONTAL),
	Scale_cut_amplitude_max(Adjustment_cut_amplitude_max, Gtk::Orientation::HORIZONTAL),
	Scale_cut_adcOffset_min(Adjustment_cut_adcOffset_min, Gtk::Orientation::HORIZONTAL),
	Scale_cut_adcOffset_max(Adjustment_cut_adcOffset_max, Gtk::Orientation::HORIZONTAL),
	Scale_cut_baselineConstant_min(Adjustment_cut_baselineConstant_min, Gtk::Orientation::HORIZONTAL),
	Scale_cut_baselineConstant_max(Adjustment_cut_baselineConstant_max, Gtk::Orientation::HORIZONTAL),
	Scale_cut_baselineSlope_min(Adjustment_cut_baselineSlope_min, Gtk::Orientation::HORIZONTAL),
	Scale_cut_baselineSlope_max(Adjustment_cut_baselineSlope_max, Gtk::Orientation::HORIZONTAL),
	Scale_cut_leadingEdgeTime_min(Adjustment_cut_leadingEdgeTime_min, Gtk::Orientation::HORIZONTAL),
	Scale_cut_leadingEdgeTime_max(Adjustment_cut_leadingEdgeTime_max, Gtk::Orientation::HORIZONTAL),
	Scale_cut_calibratedTime_min(Adjustment_cut_calibratedTime_min, Gtk::Orientation::HORIZONTAL),
	Scale_cut_calibratedTime_max(Adjustment_cut_calibratedTime_max, Gtk::Orientation::HORIZONTAL),
	Scale_cut_timeOverThreshold_min(Adjustment_cut_timeOverThreshold_min, Gtk::Orientation::HORIZONTAL),
	Scale_cut_timeOverThreshold_max(Adjustment_cut_timeOverThreshold_max, Gtk::Orientation::HORIZONTAL),
	Scale_cut_timeMax_min(Adjustment_cut_timeMax_min, Gtk::Orientation::HORIZONTAL),
	Scale_cut_timeMax_max(Adjustment_cut_timeMax_max, Gtk::Orientation::HORIZONTAL),
	Scale_zpos(Adjustment_zpos, Gtk::Orientation::HORIZONTAL),
	// histograms
	hist1d_adcMax("adcMax", 200, 0.0, 4095.0),
        hist1d_leadingEdgeTime("leadingEdgeTime", 100, 0.0, samplingTime*(NumberOfBins-1)),
        hist1d_timeOverThreshold("timeOverThreshold", 100, 0.0, samplingTime*(NumberOfBins-1)),
        hist1d_timeMax("timeMax", 100, 0.0, samplingTime*(NumberOfBins-1)),
	hist1d_adcOffset("adcOffset", 100, 0.0, 1000),
        hist1d_calibratedTime("calibratedTime", 100, 0.0, 1000),
        hist2d_occupancy("occupancy", 99, 1.0, 100.0, 8, 1.0, 9.0)
{
	// Data
	ahdc = new AhdcDetector();

	// Widgets
	set_title("ALERT monitoring");
	set_default_size(1600,990);
	set_child(VBox_main);
	
	/********************
	 * HEADER
	 * *****************/
	VBox_main.append(VBox_header);
	VBox_header.append(Label_header);
	Label_header.set_text("No file selected");
	Label_header.set_hexpand(true);
	/*******************
	 * BODY
	 * ****************/
	VBox_main.append(VBox_body);
	VBox_body.append(Book);
	Book.set_margin(10);
	Book.set_expand(true);
	Book.signal_switch_page().connect(sigc::mem_fun(*this,&Window::on_book_switch_page) );
	
	// Page 0
	Book.append_page(HBox_eventViewer, "Event Viewer");
	HBox_eventViewer.append(HPaned_eventViewer);
	HPaned_eventViewer.set_start_child(DrawingArea_event);
	HPaned_eventViewer.set_position(1000);
	DrawingArea_event.set_draw_func(sigc::mem_fun(*this, &Window::on_draw_event) );
	renderers["main_event_display"] = [this] (const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) -> void {
		this->on_draw_event(cr, width, height);
	};
	DrawingArea_event.set_name("main_event_display");
	auto HBox_waveform_view = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL,10);
	HPaned_eventViewer.set_end_child(*HBox_waveform_view);
		// button
	HBox_waveform_view->append(Button_waveform_view);
	auto HBox_button_next_waveform_view = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,15);
	// HBox_button_next_waveform_view->set_hexpand(false);
	// HBox_button_next_waveform_view->set_vexpand(false);
	Button_waveform_view.set_child(*HBox_button_next_waveform_view);
	HBox_button_next_waveform_view->set_halign(Gtk::Align::CENTER);
	HBox_button_next_waveform_view->append(*Gtk::make_managed<Gtk::Label>("next page") );
	Button_waveform_view.signal_clicked().connect( sigc::mem_fun(*this, &Window::on_button_next_waveform_view_clicked) );
		// grid
	HBox_waveform_view->append(Grid_waveforms);
	Grid_waveforms.set_expand(true);
	Grid_waveforms.set_column_homogeneous(true);
	Grid_waveforms.set_row_homogeneous(true);
	

	// Page 1
	Book.append_page(Grid_waveformsPerLayer, "Waveforms Per Layer");
	Grid_waveformsPerLayer.set_expand(true);
	Grid_waveformsPerLayer.set_column_homogeneous(true);
	Grid_waveformsPerLayer.set_row_homogeneous(true);
	// Page 2
	Book.append_page(HBox_histograms, "Histograms");
	HBox_histograms.append(Grid_histograms);
	Grid_histograms.set_expand(true);
        Grid_histograms.set_column_homogeneous(true);
        Grid_histograms.set_row_homogeneous(true);
	hist1d_adcMax.set_xtitle("adc");
        hist1d_leadingEdgeTime.set_xtitle("time (ns)");
        hist1d_timeOverThreshold.set_xtitle("time (ns)");
        hist1d_timeMax.set_xtitle("time (ns)");
	hist1d_adcOffset.set_xtitle("adc");
        hist1d_calibratedTime.set_xtitle("time (ns)");
	// page 3
	Book.append_page(Grid_occupancy, "Occupancy");
	Grid_occupancy.set_expand(true);
	Grid_occupancy.set_column_homogeneous(true);
	Grid_occupancy.set_row_homogeneous(true);
	TextBuffer_occupancy = Gtk::TextBuffer::create();
	// page 4
	Book.append_page(HBox_3Dview, "3D view");
	HBox_3Dview.append(VBox_3Dview_settings);
	//VBox_3Dview_settings.set_size_request(300,-1);
		// alpha
	auto HBox_Scale_alpha = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,10);
	HBox_Scale_alpha->set_margin_start(10);
	auto Label_alpha = Gtk::make_managed<Gtk::Label>();
	Label_alpha->set_markup("<b> alpha </b>");
	VBox_3Dview_settings.append(*HBox_Scale_alpha);
	HBox_Scale_alpha->append(*Label_alpha);
	HBox_Scale_alpha->append(Scale_alpha);
	Scale_alpha.set_hexpand(true);
	Scale_alpha.set_draw_value();
	Scale_alpha.set_digits(2);
	Adjustment_alpha->signal_value_changed().connect([this] () -> void {
				const double val = this->Adjustment_alpha->get_value();
				this->angle_alpha = val;
				DrawingArea_3Dview.queue_draw();
			});
		// beta
	auto HBox_Scale_beta = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,10);
	HBox_Scale_beta->set_margin_start(10);
	auto Label_beta = Gtk::make_managed<Gtk::Label>();
	Label_beta->set_markup("<b> beta </b>");
	VBox_3Dview_settings.append(*HBox_Scale_beta);
	HBox_Scale_beta->append(*Label_beta);
	HBox_Scale_beta->append(Scale_beta);
	Scale_beta.set_hexpand(true);
	Scale_beta.set_draw_value();
	Scale_beta.set_digits(2);
	Adjustment_beta->signal_value_changed().connect([this] () -> void {
				const double val = this->Adjustment_beta->get_value();
				this->angle_beta = val;
				DrawingArea_3Dview.queue_draw();
			});
		// gamma
	auto HBox_Scale_gamma = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,10);
	HBox_Scale_gamma->set_margin_start(10);
	auto Label_gamma = Gtk::make_managed<Gtk::Label>();
	Label_gamma->set_markup("<b> gamma </b>");
	VBox_3Dview_settings.append(*HBox_Scale_gamma);
	HBox_Scale_gamma->append(*Label_gamma);
	HBox_Scale_gamma->append(Scale_gamma);
	Scale_gamma.set_hexpand(true);
	Scale_gamma.set_draw_value();
	Scale_gamma.set_digits(2);
	Adjustment_gamma->signal_value_changed().connect([this] () -> void {
				const double val = this->Adjustment_gamma->get_value();
				this->angle_gamma = val;
				DrawingArea_3Dview.queue_draw();
			});
		// DrawingArea
	auto Separator_3Dview = Gtk::make_managed<Gtk::Separator>(Gtk::Orientation::VERTICAL);
	HBox_3Dview.append(*Separator_3Dview);
	HBox_3Dview.append(DrawingArea_3Dview);
	DrawingArea_3Dview.set_size_request(1400,-1);
	DrawingArea_3Dview.set_draw_func(sigc::mem_fun(*this, &Window::on_draw_3Dview) );
	// Page 4 (test)
	Book.append_page(DrawingArea_test, "Test");
	DrawingArea_test.set_draw_func(sigc::mem_fun(*this, &Window::on_draw_test) );

	/******************
	 * FOOTER
	 * ***************/
	VBox_main.append(VBox_footer);
	VBox_footer.append(HBox_footer);
	HBox_footer.set_margin(10);
	// settings
	HBox_footer.append(Button_settings);
	//Button_settings.set_hexpand(true);
	auto HBox_settings = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,15);
	Button_settings.set_child(*HBox_settings);
	img_settings.set("../img/icon_settings2.png");
	HBox_settings->append(img_settings );
	HBox_settings->append(*Gtk::make_managed<Gtk::Label>("settings") );
	Button_settings.signal_clicked().connect( sigc::mem_fun(*this, &Window::on_button_settings_clicked) );
	// prev
	HBox_footer.append(Button_prev);
	//Button_prev.set_hexpand(true);
	auto HBox_prev = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,15);
	Button_prev.set_child(*HBox_prev);
	img_prev.set("../img/icon_prev_off.png");
	HBox_prev->append(img_prev );
	HBox_prev->append(*Gtk::make_managed<Gtk::Label>("prev") );
	Button_prev.signal_clicked().connect( sigc::mem_fun(*this, &Window::on_button_prev_clicked) );

	// next
	HBox_footer.append(Button_next);
	auto HBox_next = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,15);
	Button_next.set_child(*HBox_next);
	img_next.set("../img/icon_next_off.png");
	HBox_next->append(img_next);
	HBox_next->append(*Gtk::make_managed<Gtk::Label>("next") );
	Button_next.signal_clicked().connect( sigc::mem_fun(*this, &Window::on_button_next_clicked) );

	// pause
	HBox_footer.append(Button_pause);
	auto HBox_pause = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,20);
	Button_pause.set_child(*HBox_pause);
	img_pause.set("../img/icon_pause_off.png");
	HBox_pause->append(img_pause );
	HBox_pause->append(*Gtk::make_managed<Gtk::Label>("pause") );
	Button_pause.signal_clicked().connect( sigc::mem_fun(*this, &Window::on_button_pause_clicked) );

	// run
	HBox_footer.append(Button_run);
	auto HBox_run = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,20);
	Button_run.set_child(*HBox_run);
	img_run.set("../img/icon_run_off.png");
	HBox_run->append(img_run);
	HBox_run->append(*Gtk::make_managed<Gtk::Label>("run") );
	Button_run.signal_clicked().connect( sigc::mem_fun(*this, &Window::on_button_run_clicked) );

	// zpos
	HBox_footer.append(Button_zpos);
	auto HBox_zpos = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,20);
	Button_zpos.set_child(*HBox_zpos);
	img_zpos.set("../img/icon_zpos.png");
	HBox_zpos->append(img_zpos);
	HBox_zpos->append(*Gtk::make_managed<Gtk::Label>("zpos") );
	Button_zpos.signal_clicked().connect( sigc::mem_fun(*this, &Window::on_button_zpos_clicked) );
	
    // restart histograms
	HBox_footer.append(Button_restart_histo);
	auto HBox_restart_histo = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,20);
	Button_restart_histo.set_child(*HBox_restart_histo);
	img_restart_histo.set("../img/icon_reset_on.png");
	HBox_restart_histo->append(img_restart_histo);
	HBox_restart_histo->append(*Gtk::make_managed<Gtk::Label>("restart_histo") );
	Button_restart_histo.signal_clicked().connect([this] () -> void {
                printf("Restart histograms...");
                restart_histograms();
                update_gui();
			});
	

	auto HBox_entry_event_number = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,10);
	HBox_footer.append(*HBox_entry_event_number);
	HBox_entry_event_number->append(*Gtk::make_managed<Gtk::Label>("Event number : "));
	HBox_entry_event_number->append(Entry_event_number);
	Entry_event_number.set_text("0");
	Entry_event_number.set_max_length(6);
	//Entry_event_number.set_width_chars(6);
	Entry_event_number.set_max_width_chars(6);
	Entry_event_number.select_region(0, Entry_event_number.get_text_length());
	Entry_event_number.signal_activate().connect(sigc::mem_fun(*this, &Window::on_entry_event_number_activate));

	// middle
	HBox_footer.append(HBox_info);
	HBox_info.set_hexpand(true);
	HBox_info.append(Label_info);
	Label_info.set_text("No data");

	// hipo4
	HBox_footer.append(Button_hipo4);
	auto HBox_hipo4 = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,20);
	Button_hipo4.set_child(*HBox_hipo4);
	img_hipo4.set("../img/icon_file_on.png");
	HBox_hipo4->append(img_hipo4);
	HBox_hipo4->append(*Gtk::make_managed<Gtk::Label>("hipo4") );
	Button_hipo4.signal_clicked().connect( sigc::mem_fun(*this, &Window::on_button_hipo4_clicked) );

	// reset
	HBox_footer.append(Button_reset);
	auto HBox_reset = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,20);
	Button_reset.set_child(*HBox_reset);
	img_reset.set("../img/icon_reset_off.png");
	HBox_reset->append(img_reset);
	HBox_reset->append(*Gtk::make_managed<Gtk::Label>("reset") );
	Button_reset.signal_clicked().connect( sigc::mem_fun(*this, &Window::on_button_reset_clicked) );
	
	//VBox_footer.append(*Gtk::make_managed<Gtk::Label>("Footer") );
	
	/**************************
	 * Go back in eventViewer
	 * **********************/

	// Left click : Display waveform in another window
	auto primary_mouse_click = Gtk::GestureClick::create();
	primary_mouse_click->set_button(GDK_BUTTON_PRIMARY);
	primary_mouse_click->signal_pressed().connect(sigc::mem_fun(*this, &Window::on_primary_button_clicked));
	DrawingArea_event.add_controller(primary_mouse_click);
	
	// Right-click : Save as PDF
	auto secondary_mouse_click = Gtk::GestureClick::create();
	secondary_mouse_click->set_button(GDK_BUTTON_SECONDARY);
	//secondary_mouse_click->signal_pressed().connect(sigc::mem_fun(*this, &Window::ask_user_confirmation));
	secondary_mouse_click->signal_pressed().connect([this, secondary_mouse_click] (int n_press, double x, double y) -> void {
		auto widget = secondary_mouse_click->get_widget();
		std::string name = widget->get_name();
		int width = widget->get_width();
		int height = widget->get_height();
		std::cout << "Widget name : " << name << std::endl;
		//ask_user_confirmation_to_save_as_pdf(name, width, height);

		on_secondary_button_clicked(n_press, x, y, name, width, height);

	});
	DrawingArea_event.add_controller(secondary_mouse_click);
}

/** Destructor */
Window::~Window() {
	// nothing
	delete ahdc;
}

void Window::add_scale_item(Gtk::Box* parent, std::string name, 
	Gtk::Scale & scale_min, Glib::RefPtr<Gtk::Adjustment> adjustment_min, double & val_min,
	Gtk::Scale & scale_max, Glib::RefPtr<Gtk::Adjustment> adjustment_max, double & val_max) {
	
	// separator
	auto separator = Gtk::make_managed<Gtk::Separator>();
	parent->append(*separator);	
	// label
	auto label = Gtk::make_managed<Gtk::Label>();
	label->set_markup(name.c_str());
	parent->append(*label);
	// Min
	auto box_min = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,10);
	parent->append(*box_min);
	box_min->set_margin_start(10);
	box_min->append(*Gtk::make_managed<Gtk::Label>("MIN"));
	box_min->append(scale_min);
	scale_min.set_hexpand(true);
	scale_min.set_draw_value();
	scale_min.set_digits(0);
	adjustment_min->signal_value_changed().connect([adjustment_min, &val_min, this] () -> void {
				const double val = adjustment_min->get_value();
				val_min = val;
                this->update_gui();
				//std::cout << name << " min : " << val << std::endl;
			});
	// Max
	auto box_max = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,10);
	parent->append(*box_max);
	box_max->set_margin_start(10);
	box_max->append(*Gtk::make_managed<Gtk::Label>("MAX"));
	box_max->append(scale_max);
	scale_max.set_hexpand(true);
	scale_max.set_draw_value();
	scale_max.set_digits(0);
	adjustment_max->signal_value_changed().connect([adjustment_max, &val_max, this] () -> void {
				const double val = adjustment_max->get_value();
				val_max = val;
				//std::cout << name << " max : " << val << std::endl;
                this->update_gui();
			});
//Glib::RefPtr<Gtk::Adjustment> Window::Adjustment_cut_adcOffset_min
}

void Window::add_check_button(Gtk::Box* parent, std::string name, Gtk::CheckButton & button, bool & flag) {
	auto box = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,10);
	auto label = Gtk::make_managed<Gtk::Label>();
	label->set_markup(name.c_str());
	parent->append(*box);
	box->append(*label);
	box->append(button);
	button.signal_toggled().connect([this, &button , &flag, name] () -> void {
				flag = button.get_active();
                update_gui();
                printf("flag %s : %s\n", name.c_str(), flag ? "ON" : "OFF");
			});
}

void Window::on_button_settings_clicked(){
	std::cout << "Open settings tab ..." << std::endl;

	// Already built: just show it again
	if (Window_settings) {
		Window_settings->present();
		return;
	}
	// Initialization
	Window_settings = Gtk::make_managed<Gtk::Window>();
	Window_settings->set_hide_on_close(true);
	auto VBox_settings = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL);
	auto HBox_CheckButton_apply_wfType_cuts = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,10);
	auto HBox_CheckButton_apply_raw_cuts = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,10);
	auto HBox_CheckButton_wfTypes = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,10);
	HBox_CheckButton_wfTypes->set_halign(Gtk::Align::CENTER);
	// Window for settings
	Window_settings->set_title("Settings");
	Window_settings->set_default_size(800,300);
	Window_settings->set_child(*VBox_settings);

	// --- More filtering tools
	auto Label_more = Gtk::make_managed<Gtk::Label>();
    Label_more->set_markup("<span foreground='red'> <b> Event filtering (use button: next)</b> </span>");
	Label_more->set_margin_top(10);
	VBox_settings->append(*Label_more);
	auto HBox_more = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL, 10);
	HBox_more->set_halign(Gtk::Align::CENTER);
	HBox_more->set_margin_top(10);
	HBox_more->set_margin_start(10);
	HBox_more->set_margin_bottom(10);
	VBox_settings->append(*HBox_more);
	//auto VBox_more_col1 = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 10);
	//auto VBox_more_col2 = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 10);
	// HBox_more->append(*VBox_more_col1);
	// HBox_more->append(*Gtk::make_managed<Gtk::Separator>());
	// HBox_more->append(*VBox_more_col2);

	add_check_button(HBox_more, "Event with tracks", CheckButton_event_with_tracks, flag_wfType_event_with_tracks);
	add_check_button(HBox_more, "Hits in all layers", CheckButton_hits_in_all_layers, flag_wfType_event_hits_in_all_layers);
	add_check_button(HBox_more, "Hits in all superlayers", CheckButton_hits_in_all_superlayers, flag_wfType_event_hits_in_all_superlayers);


	// A lot of CheckButton(s)
	VBox_settings->append(*HBox_CheckButton_apply_wfType_cuts);
	HBox_CheckButton_apply_wfType_cuts->set_halign(Gtk::Align::CENTER);
	HBox_CheckButton_apply_wfType_cuts->set_margin_top(10);
	HBox_CheckButton_apply_wfType_cuts->set_margin_start(10);
	HBox_CheckButton_apply_wfType_cuts->set_margin_bottom(10);
	auto Label_apply_wfType_cuts = Gtk::make_managed<Gtk::Label>();
    Label_apply_wfType_cuts->set_markup("<span foreground='red'> <b> Apply wfType cuts (yes/no) </b> </span>");
	HBox_CheckButton_apply_wfType_cuts->append(*Label_apply_wfType_cuts);
	HBox_CheckButton_apply_wfType_cuts->append(CheckButton_apply_wfType_cuts);
	CheckButton_apply_wfType_cuts.signal_toggled().connect([this] () -> void {
				flag_apply_wfType_cuts = this->CheckButton_apply_wfType_cuts.get_active();
                printf("Apply wfType cuts ? : %s\n", flag_apply_wfType_cuts ? "YES" : "NO");
                update_gui();
			});
    CheckButton_apply_wfType_cuts.set_active(false);
        // wfTypes
	VBox_settings->append(*HBox_CheckButton_wfTypes);
	HBox_CheckButton_wfTypes->set_margin_bottom(10);
    //HBox_CheckButton_wfTypes->set_homogeneous();
	auto Label_wfType = Gtk::make_managed<Gtk::Label>();
    Label_wfType->set_markup("<b> wfTypes</b>");
	HBox_CheckButton_wfTypes->append(*Label_wfType);
        // wfType_0
	HBox_CheckButton_wfTypes->append(*Gtk::make_managed<Gtk::Label>("0"));
	HBox_CheckButton_wfTypes->append(CheckButton_wfType_0);
	CheckButton_wfType_0.signal_toggled().connect([this] () -> void {
				flag_wfType_0 = this->CheckButton_wfType_0.get_active();
                update_gui();
                printf("wfType_0 : %s\n", flag_wfType_0 ? "ON" : "OFF");
			});
    CheckButton_wfType_0.set_active();
        // wfType_1
	HBox_CheckButton_wfTypes->append(*Gtk::make_managed<Gtk::Label>("1"));
	HBox_CheckButton_wfTypes->append(CheckButton_wfType_1);
	CheckButton_wfType_1.signal_toggled().connect([this] () -> void {
				flag_wfType_1 = this->CheckButton_wfType_1.get_active();
                update_gui();
                printf("wfType_1 : %s\n", flag_wfType_1 ? "ON" : "OFF");
			});
    CheckButton_wfType_1.set_active();
        // wfType_2
	HBox_CheckButton_wfTypes->append(*Gtk::make_managed<Gtk::Label>("2"));
	HBox_CheckButton_wfTypes->append(CheckButton_wfType_2);
	CheckButton_wfType_2.signal_toggled().connect([this] () -> void {
				flag_wfType_2 = this->CheckButton_wfType_2.get_active();
                update_gui();
                printf("wfType_2 : %s\n", flag_wfType_2 ? "ON" : "OFF");
			});
    CheckButton_wfType_2.set_active();
        // wfType_3
	HBox_CheckButton_wfTypes->append(*Gtk::make_managed<Gtk::Label>("3"));
	HBox_CheckButton_wfTypes->append(CheckButton_wfType_3);
	CheckButton_wfType_3.signal_toggled().connect([this] () -> void {
				flag_wfType_3 = this->CheckButton_wfType_3.get_active();
                update_gui();
                printf("wfType_3 : %s\n", flag_wfType_3 ? "ON" : "OFF");
			});
    CheckButton_wfType_3.set_active(false);
        // wfType_4
	HBox_CheckButton_wfTypes->append(*Gtk::make_managed<Gtk::Label>("4"));
	HBox_CheckButton_wfTypes->append(CheckButton_wfType_4);
	CheckButton_wfType_4.signal_toggled().connect([this] () -> void {
				flag_wfType_4 = this->CheckButton_wfType_4.get_active();
                update_gui();
                printf("wfType_4 : %s\n", flag_wfType_4 ? "ON" : "OFF");
			});
    CheckButton_wfType_4.set_active(false);
        // wfType_5
	HBox_CheckButton_wfTypes->append(*Gtk::make_managed<Gtk::Label>("5"));
	HBox_CheckButton_wfTypes->append(CheckButton_wfType_5);
	CheckButton_wfType_5.signal_toggled().connect([this] () -> void {
				flag_wfType_5 = this->CheckButton_wfType_5.get_active();
                update_gui();
                printf("wfType_5 : %s\n", flag_wfType_5 ? "ON" : "OFF");
			});
    CheckButton_wfType_5.set_active(false);
		// wfType_6
	HBox_CheckButton_wfTypes->append(*Gtk::make_managed<Gtk::Label>("6"));
	HBox_CheckButton_wfTypes->append(CheckButton_wfType_6);
	CheckButton_wfType_6.signal_toggled().connect([this] () -> void {
				flag_wfType_6 = this->CheckButton_wfType_6.get_active();
                update_gui();
                printf("wfType_6 : %s\n", flag_wfType_6 ? "ON" : "OFF");
			});
    CheckButton_wfType_6.set_active(false);
    // Apply raw cuts
	VBox_settings->append(*HBox_CheckButton_apply_raw_cuts);
	HBox_CheckButton_apply_raw_cuts->set_halign(Gtk::Align::CENTER);
	HBox_CheckButton_apply_raw_cuts->set_margin_top(10);
	HBox_CheckButton_apply_raw_cuts->set_margin_start(10);
	HBox_CheckButton_apply_raw_cuts->set_margin_bottom(10);
	auto Label_apply_raw_cuts = Gtk::make_managed<Gtk::Label>();
    Label_apply_raw_cuts->set_markup("<span foreground='red'> <b> Apply raw cuts (yes/no) </b> </span>");
	HBox_CheckButton_apply_raw_cuts->append(*Label_apply_raw_cuts);
	HBox_CheckButton_apply_raw_cuts->append(CheckButton_apply_raw_cuts);
	CheckButton_apply_raw_cuts.signal_toggled().connect([this] () -> void {
				flag_apply_raw_cuts = this->CheckButton_apply_raw_cuts.get_active();
                printf("Apply raw cuts ? : %s\n", flag_apply_raw_cuts ? "YES" : "NO");
                update_gui();
			});
    CheckButton_apply_raw_cuts.set_active(false);

	auto HBox_raw_cuts = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL, 10);
	HBox_raw_cuts->set_margin_bottom(10);
	auto VBox_raw_cuts_col1 = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 10);
	auto VBox_raw_cuts_col2 = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 10);
	VBox_settings->append(*HBox_raw_cuts);
	HBox_raw_cuts->append(*VBox_raw_cuts_col1);
	HBox_raw_cuts->append(*Gtk::make_managed<Gtk::Separator>());
	HBox_raw_cuts->append(*VBox_raw_cuts_col2);

    // adcMax
	add_scale_item(VBox_raw_cuts_col1, "<b> amplitude </b>",
		Scale_cut_amplitude_min, Adjustment_cut_amplitude_min, cut_amplitude_min, 
		Scale_cut_amplitude_max, Adjustment_cut_amplitude_max, cut_amplitude_max);
	
	// calibratedTime
	add_scale_item(VBox_raw_cuts_col1, "<b> calibratedTime </b>",
		Scale_cut_calibratedTime_min, Adjustment_cut_calibratedTime_min, cut_calibratedTime_min, 
		Scale_cut_calibratedTime_max, Adjustment_cut_calibratedTime_max, cut_calibratedTime_max);
	
	// timeOverThreshold 
	add_scale_item(VBox_raw_cuts_col1, "<b> timeOverThreshold </b>",
		Scale_cut_timeOverThreshold_min, Adjustment_cut_timeOverThreshold_min, cut_timeOverThreshold_min, 
		Scale_cut_timeOverThreshold_max, Adjustment_cut_timeOverThreshold_max, cut_timeOverThreshold_max);
	
	// timeMax 
	add_scale_item(VBox_raw_cuts_col1, "<b> timeMax </b>",
		Scale_cut_timeMax_min, Adjustment_cut_timeMax_min, cut_timeMax_min, 
		Scale_cut_timeMax_max, Adjustment_cut_timeMax_max, cut_timeMax_max);

    // adcOffset
	add_scale_item(VBox_raw_cuts_col2, "<b> adcOffset </b>",
		Scale_cut_adcOffset_min, Adjustment_cut_adcOffset_min, cut_adcOffset_min, 
		Scale_cut_adcOffset_max, Adjustment_cut_adcOffset_max, cut_adcOffset_max);

	// Baseline constant form the a linear interpolation using the first four samples
	add_scale_item(VBox_raw_cuts_col2, "<b> baseline constant </b>",
		Scale_cut_baselineConstant_min, Adjustment_cut_baselineConstant_min, cut_baselineConstant_min, 
		Scale_cut_baselineConstant_max, Adjustment_cut_baselineConstant_max, cut_baselineConstant_max);
	// Baseline slope form the a linear interpolation using the first four samples
	add_scale_item(VBox_raw_cuts_col2, "<b> baseline slope </b>",
		Scale_cut_baselineSlope_min, Adjustment_cut_baselineSlope_min, cut_baselineSlope_min, 
		Scale_cut_baselineSlope_max, Adjustment_cut_baselineSlope_max, cut_baselineSlope_max);

	// leadingEdgeTime
	add_scale_item(VBox_raw_cuts_col2, "<b> leadingEdgeTime </b>",
		Scale_cut_leadingEdgeTime_min, Adjustment_cut_leadingEdgeTime_min, cut_leadingEdgeTime_min, 
		Scale_cut_leadingEdgeTime_max, Adjustment_cut_leadingEdgeTime_max, cut_leadingEdgeTime_max);	

    // display window	
    Window_settings->present();
}

// inspired by button next
void Window::on_button_prev_clicked(){
	std::cout << "Process prev event ..." << std::endl;
	// update icons
	if (hipo_nEvent <= 1) {
		img_prev.set("../img/icon_prev_off.png"); img_prev.queue_draw();
		return;
	} else {
		img_prev.set("../img/icon_prev_on.png"); img_prev.queue_draw();
	}
	img_next.set("../img/icon_next_on.png"); img_next.queue_draw();
	img_pause.set("../img/icon_pause_on.png"); img_pause.queue_draw();
	img_run.set("../img/icon_run_on.png"); img_run.queue_draw();
	img_hipo4.set("../img/icon_file_off.png"); img_hipo4.queue_draw();
	img_reset.set("../img/icon_reset_on.png"); img_reset.queue_draw();

	if (filename.size() == 0) {
		return;
	}

	Glib::signal_timeout().connect([this] () -> bool {
				if (is_paused) {return false;}
				if (this->dataEventAction(--hipo_nEvent)) {
					if (nWF == 0) {return true;} // continue the timeout
					else {return false;} // stop the timeout
				}
				else {return false;} // stop the timeout
			}, 20); // call every 10 ms

}

void Window::on_button_next_clicked(){
	std::cout << "Process next event ..." << std::endl;
	is_paused = false;
	is_reset = false;
	// update icons
	if (hipo_nEvent > 1) {
		img_prev.set("../img/icon_prev_on.png"); img_prev.queue_draw();
	}
	img_next.set("../img/icon_next_on.png"); img_next.queue_draw();
	img_pause.set("../img/icon_pause_on.png"); img_pause.queue_draw();
	img_run.set("../img/icon_run_on.png"); img_run.queue_draw();
	img_hipo4.set("../img/icon_file_off.png"); img_hipo4.queue_draw();
	img_reset.set("../img/icon_reset_on.png"); img_reset.queue_draw();
	if (filename.size() == 0) {
		return;
	}

	Glib::signal_timeout().connect([this] () -> bool {
				if (is_paused) {return false;}
				if (this->dataEventAction()) {
					if (nWF == 0 || (flag_wfType_event_with_tracks && ntracks == 0)) {return true;} // continue the timeout
					else {return false;} // stop the timeout
				}
				else {return false;} // stop the timeout
			}, 20); // call every 10 ms
}

void Window::on_button_next_waveform_view_clicked(){
	//seed_waveform_view += 8;
	std::cout << "Seed for waveform view is " << seed_waveform_view << std::endl;
	drawWaveforms(true);
}

void Window::on_button_pause_clicked(){
	std::cout << "Pause ..." << std::endl;
	is_paused = true;
	// update icons
	//img_prev.set("../img/icon_prev_off.png"); img_prev.queue_draw();
	//img_next.set("../img/icon_next_off.png"); img_next.queue_draw();
	img_pause.set("../img/icon_pause_off.png"); img_pause.queue_draw();
	//img_run.set("../img/icon_run_off.png"); img_run.queue_draw();
	//img_hipo4.set("../img/icon_file_off.png"); img_hipo4.queue_draw();
	//img_reset.set("../img/icon_reset_off.png"); img_reset.queue_draw();
	drawWaveforms();
	drawWaveformsPerLayer();
}

void Window::on_button_run_clicked(){
	std::cout << "Run ..." << std::endl;
	is_paused = false;
	is_reset = false;
	// update icons
	if (hipo_nEvent > 1) {
		img_prev.set("../img/icon_prev_on.png"); img_prev.queue_draw();
	}
	img_next.set("../img/icon_next_on.png"); img_next.queue_draw();
	img_pause.set("../img/icon_pause_on.png"); img_pause.queue_draw();
	img_run.set("../img/icon_run_on.png"); img_run.queue_draw();
	img_hipo4.set("../img/icon_file_off.png"); img_hipo4.queue_draw();
	img_reset.set("../img/icon_reset_on.png"); img_reset.queue_draw();
	if (filename.size() == 0) {
                return;
        }

	Glib::signal_timeout().connect([this] () -> bool {
				if (is_paused || is_reset) {return false;}
				if (this->dataEventAction()) {
					return true; // continue the timeout
					//return true && (hipo_nEvent < 10000); 
				}
				else {return false;} // stop the timeout
                        }, 20); // call every 10 ms
}

void Window::on_button_zpos_clicked(){
	
	if (Window_zpos) {
		Window_zpos->present();
		return;
	}

	Window_zpos = Gtk::make_managed<Gtk::Window>();
	Window_zpos->set_hide_on_close(true);
	auto HBox_zpos = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL,10);
	HBox_zpos->set_margin(10);
	Window_zpos->set_title("zpos");
	Window_zpos->set_default_size(500,30);
	Window_zpos->set_child(*HBox_zpos);
	HBox_zpos->append(*Gtk::make_managed<Gtk::Label>("zpos"));
	HBox_zpos->append(Scale_zpos);
	Scale_zpos.set_hexpand(true);
	Scale_zpos.set_draw_value();
	Scale_zpos.set_digits(0);
	Adjustment_zpos->signal_value_changed().connect(sigc::mem_fun(*this, &Window::on_zpos_value_changed));
	Window_zpos->present();
}

void Window::on_button_hipo4_clicked(){
	std::cout << "Open file dialog ..." << std::endl;

	auto dialog = Gtk::FileDialog::create();

	// Add filters, so that only certain file types can be selected:
	auto filters = Gio::ListStore<Gtk::FileFilter>::create();

	auto filter_hipo4 = Gtk::FileFilter::create();
	filter_hipo4->set_name("Hipo files");
	filter_hipo4->add_pattern("*.hipo");
	filters->append(filter_hipo4);
	
	auto filter_evio = Gtk::FileFilter::create();
	filter_evio->set_name("Evio files");
	filter_evio->add_pattern("*.evio");
	filters->append(filter_evio);
	
	auto filter_text = Gtk::FileFilter::create();
	filter_text->set_name("Text files");
	filter_text->add_mime_type("text/plain");
	filters->append(filter_text);

	auto filter_cpp = Gtk::FileFilter::create();
	filter_cpp->set_name("C/C++ files");
	filter_cpp->add_mime_type("text/x-c");
	filter_cpp->add_mime_type("text/x-c++");
	filter_cpp->add_mime_type("text/x-c-header");
	filters->append(filter_cpp);

	auto filter_any = Gtk::FileFilter::create();
	filter_any->set_name("Any files");
	filter_any->add_pattern("*");
	filters->append(filter_any);

	dialog->set_filters(filters);

	// Show the dialog and wait for a user response:
	dialog->open(sigc::bind(sigc::mem_fun(*this, &Window::on_file_dialog_finish), dialog));
}
void Window::on_file_dialog_finish(const Glib::RefPtr<Gio::AsyncResult>& result, const Glib::RefPtr<Gtk::FileDialog>& dialog) {
	// Handle the response:
	try
	{
		auto file = dialog->open_finish(result);

		// Notice that this is a std::string, not a Glib::ustring.
		filename = file->get_path();
		std::cout << "File selected : " <<  filename << std::endl;
		
		// Possible actions
		img_prev.set("../img/icon_prev_off.png"); img_prev.queue_draw();
		img_next.set("../img/icon_next_on.png"); img_next.queue_draw();
		img_pause.set("../img/icon_pause_off.png"); img_pause.queue_draw();
		img_run.set("../img/icon_run_on.png"); img_run.queue_draw();
		img_hipo4.set("../img/icon_file_off.png"); img_hipo4.queue_draw();
		img_reset.set("../img/icon_reset_off.png"); img_reset.queue_draw();

		// Config hipo reader
		hipo_reader.open(filename.c_str());
		hipo_reader.readDictionary(hipo_factory);
		adcBank = hipo::bank(hipo_factory.getSchema("AHDC::adc"));
		wfBank = hipo::bank(hipo_factory.getSchema("AHDC::wf"));
		trackBank = hipo::bank(hipo_factory.getSchema("AHDC::kftrack"));
		hitBank = hipo::bank(hipo_factory.getSchema("AHDC::hits"));
		runBank = hipo::bank(hipo_factory.getSchema("RUN::config"));
		recEventBank = hipo::bank(hipo_factory.getSchema("REC::Event"));
		hipo_nEventMax = hipo_reader.getEntries();

		// label info
		this->Label_header.set_text(TString::Format("File selected : %s", filename.c_str()).Data() );
		Label_info.set_text(TString::Format("/%lu, Progress : %.2lf %%, Number of WF : %d ..., ntracks : %d", hipo_nEventMax, 100.0*hipo_nEvent/hipo_nEventMax, nWF, ntracks).Data());
		Label_info.queue_draw();
	}
	catch (const Gtk::DialogError& err)
	{
		// Can be thrown by dialog->open_finish(result).
		std::cout << "No file selected. " << err.what() << std::endl;
	}
	catch (const Glib::Error& err)
	{
		std::cout << "Unexpected exception. " << err.what() << std::endl;
	}
}

void Window::on_button_reset_clicked(){
	std::cout << "Reset ..." << std::endl;
	is_reset = true;
	filename = "";
	// update icons
	img_prev.set("../img/icon_prev_off.png"); img_prev.queue_draw();
	img_next.set("../img/icon_next_off.png"); img_next.queue_draw();
	img_pause.set("../img/icon_pause_off.png"); img_pause.queue_draw();
	img_run.set("../img/icon_run_off.png"); img_run.queue_draw();
	img_hipo4.set("../img/icon_file_on.png"); img_hipo4.queue_draw();
	img_reset.set("../img/icon_reset_off.png"); img_reset.queue_draw();
	// ...
	hipo_nEvent = 0;
	hipo_nEventMax = 1;
	clearAhdcData();
    restart_histograms();
    update_gui();
	// Reset occupancy
	// Update Label
	Label_info.set_text("No data"); Label_info.queue_draw();
	Label_header.set_text("No file selected"); Label_header.queue_draw();
}

void Window::on_book_switch_page(Gtk::Widget * page, guint page_num) { 
	std::string page_name;
	switch (page_num) {
		case 0 :
			page_name = "Event Viewer";
			DrawingArea_event.queue_draw();
			drawWaveforms();
			break;
		case 1 :
			page_name = "Waveforms Per Layer";
			drawWaveformsPerLayer();
			break;
		case 2 :
			page_name = "Histograms";
			drawHistograms();
			break;
		case 3 :
			page_name = "Occupancy";
			drawOccupancy();
			break;
		case 4 :
			page_name = "3D view";
			break;
		default :
			page_name = "Unknown process";
	}
	std::cout << "Switch to " << page_name << " tab ..." << std::endl;
}

void Window::on_draw_event(const Cairo::RefPtr<Cairo::Context>& cr, int width, int height){
	fCanvas canvas(width, height, -80, 80, -80, 80);
	int window_size = std::min(width,height);
	canvas.set_top_margin(0.05*window_size);
	canvas.set_bottom_margin(0.05*window_size);
	canvas.set_left_margin(0.05*window_size);
	//canvas.set_right_margin(0.05*window_size);
	canvas.set_right_margin(0.15*window_size);
	canvas.set_frame_line_width(0.005);
	canvas.set_stick_width(0.002);
	canvas.set_label_size(0.5);
	canvas.set_title_size(0.6);
	canvas.set_x_start(-80);
	canvas.set_x_end(80);
	canvas.set_y_start(-80);
	canvas.set_y_end(80);
	canvas.define_coord_system(cr);
	canvas.do_not_draw_secondary_stick();
	char face_name[50];
	sprintf(face_name, "(x,y) view in plane z = %.2lf mm", zpos);
	canvas.draw_title(cr, face_name);
	canvas.draw_xtitle(cr, "");
	canvas.draw_ytitle(cr, "");
	canvas.draw_frame(cr);
	// x coord to width
	auto x2w = [canvas] (double x) {
		return canvas.x2w(x);
	};
	// y coord to height
	auto y2h = [canvas] (double y) {
		return canvas.y2h(y);
	};

	int seff = canvas.get_seff();
	int heff = canvas.get_heff();
	int weff = canvas.get_weff();
	double x_start = canvas.get_x_start();
	double x_end = canvas.get_x_end();
	double y_start = canvas.get_y_start();
	double y_end = canvas.get_y_end();
	// Draw axis orientation
	cr->set_source_rgb(0.0, 0.0, 0.0);
	cr->set_line_width(0.003*seff);
		// x axis
	cr->move_to(x2w(-70), y2h(-70));
	cr->line_to(x2w(-70+20), y2h(-70));
	cr->stroke();
	cr->move_to(x2w(-70+20), y2h(-70));
	cr->line_to(x2w(-70+20) + 20*cos(M_PI-0.25*M_PI), y2h(-70) + 10*sin(M_PI-0.25*M_PI));
	cr->line_to(x2w(-70+20) + 20*cos(M_PI+0.25*M_PI), y2h(-70) + 10*sin(M_PI+0.25*M_PI));
	cr->close_path();
	cr->fill();
	{ // x axis label
		cr->set_source_rgb(0.0, 0.0, 0.0);
		cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
		cr->set_font_size(1.2*canvas.get_label_size());
		Cairo::TextExtents te;
		cr->get_text_extents("x", te);
		cr->move_to(x2w(-70+20)+3, y2h(-70)+3);
		cr->show_text("x");
	}
		// y axis
	cr->move_to(x2w(-70), y2h(-70));
	cr->line_to(x2w(-70), y2h(-70+20));
	cr->stroke();
	cr->move_to(x2w(-70), y2h(-70+20));
	cr->line_to(x2w(-70) + 10*cos(M_PI+0.25*M_PI), y2h(-70+20) - 20*sin(M_PI+0.25*M_PI)); // minus because of the orientation :-(
	cr->line_to(x2w(-70) + 10*cos(-0.25*M_PI), y2h(-70+20) - 20*sin(-0.25*M_PI));
	cr->close_path();
	cr->fill();
	{ // y axis label
		cr->set_source_rgb(0.0, 0.0, 0.0);
		cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
		cr->set_font_size(1.2*canvas.get_label_size());
		Cairo::TextExtents te;
		cr->get_text_extents("y", te);
		cr->move_to(x2w(-70)-3-te.width, y2h(-70+20)+3);
		cr->show_text("y");
	}
		// z axis
	cr->set_source_rgb(1.0, 0.0, 0.0);
	cr->move_to(x2w(-70)+10, y2h(-70));
	cr->arc(x2w(-70),y2h(-70), 10, 0, 2*M_PI);
	cr->stroke();
	cr->move_to(x2w(-70)+3, y2h(-70));
	cr->arc(x2w(-70),y2h(-70), 3, 0, 2*M_PI);
	cr->fill();
	// Draw center
	cr->set_source_rgba(0.0, 0.0, 0.0,0.5);
	cr->move_to(x2w(0)+3, y2h(0));
	cr->arc(x2w(0),y2h(0), 3, 0, 2*M_PI);
	cr->fill();
	{ // z axis label
		cr->set_source_rgb(1.0, 0.0, 0.0);
		cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
		cr->set_font_size(1.5*canvas.get_label_size());
		Cairo::TextExtents te;
		cr->get_text_extents("z", te);
		cr->move_to(x2w(-70) + 13, y2h(-70) + 13 + te.height);
		cr->show_text("z");
	}
		
	// Draw color palette
	double zmin = minADC;
	double zmax = maxADC;

	//printf("zmin : %.0lf, zmax : %.0lf\n", zmin, zmax);
	fColorPalette Palette(2, 2);
	cr->set_source_rgb(0.0, 0.0, 0.0);
	cr->set_line_width(0.005*seff);
	cr->move_to(x2w(80) + 0.01*window_size, y2h(-80)); // 0.1*window_size is the extra margin of right_margin
	cr->line_to(x2w(80) + 0.1*window_size, y2h(-80));
	cr->line_to(x2w(80) + 0.1*window_size, y2h(80));
	cr->stroke();
	for (int i = 0; i < Palette.get_ncolors(); i++) {
		int ncolors = Palette.get_ncolors();
		fColor rgb = Palette.get_color(i);
		double slope = 160.0/(ncolors); // == 80 - (-80)
		double z = slope*(i-0.0) - 80.0;
		cr->set_source_rgb(rgb.r, rgb.g, rgb.b);
		cr->move_to(x2w(80) + 0.01*window_size, y2h(z));
		cr->line_to(x2w(80) +  0.1*window_size, y2h(z));
		cr->line_to(x2w(80) +  0.1*window_size, y2h(z+1.0*slope));
		cr->line_to(x2w(80) + 0.01*window_size, y2h(z+1.0*slope));
		cr->close_path();
		cr->fill();
	}
	{ // Draw zmax
		char buffer[50];
		sprintf(buffer, "%.0lf", zmax);
		//fColor rgb = Palette.get_color(Palette.get_ncolors()-1);
		fColor rgb({0.0,0.0,0.0});
		cr->set_source_rgb(rgb.r, rgb.g, rgb.b);
		cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
		cr->set_font_size(canvas.get_label_size());
		Cairo::TextExtents te;
		cr->get_text_extents(buffer, te);
		cr->move_to(x2w(80) + 0.05*window_size - 0.5*te.width, y2h(80) - 0.1*canvas.get_top_margin());
		cr->show_text(buffer);
	}
	// Draw zmin
	{ 
		char buffer[50];
		sprintf(buffer, "%.0lf", zmin);
		fColor rgb = Palette.get_color(0);
		cr->set_source_rgb(rgb.r, rgb.g, rgb.b);
		cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
		cr->set_font_size(canvas.get_label_size());
		Cairo::TextExtents te;
		cr->get_text_extents(buffer, te);
		cr->move_to(x2w(80) + 0.05*window_size - 0.5*te.width, y2h(-80) + 0.1*canvas.get_top_margin() + te.height);
		cr->show_text(buffer);
	}	
	// Draw AHDC geometry	
	for (int s = 0; s < ahdc->GetNumberOfSectors(); s++) {
		for (int sl = 0; sl < ahdc->GetSector(s)->GetNumberOfSuperLayers(); sl++){
			for (int l = 0; l < ahdc->GetSector(s)->GetSuperLayer(sl)->GetNumberOfLayers(); l++){
				for (int w = 0; w < ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetNumberOfWires(); w++){
					AhdcWire* wire = ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetWire(w);
					// max radius == 68 cm
					// the distance between to wires of the last layer (radius == 68 cm) is
					// d = | exp((n+1)*theta) - exp(n*theta) | * radius
					// theta == 360°/99; 99 is the number of wires of this layer
					// so d = radius*sqrt( (cos(theta) -1)^2 + sin(theta)^2) 
					// so d = 4.315
					// marker radius should be < d/2, we take 2.0
					double marker_size = std::min(2.0*weff/(x_end-x_start), 2.0*heff/(y_end-y_start));
					cr->set_line_width(0.002*seff);
					cr->set_source_rgba(0.0, 0.0, 0.0,0.5);
					// if the previous reference point of the cairo context is not in the curve (when using cr->arc(...))
					// a straight line is added from the previous point to the place where the arc is started
					// solution : move_to the start place before setting the path
					//printf("%lf %lf %lf\n", wire->x, wire->y, wire->z);
					cr->move_to(x2w(wire->x) + marker_size, y2h(wire->y)); // correspond to angle == 0 
					cr->arc(x2w(wire->x), y2h(wire->y) , marker_size, 0, 2*M_PI);
					cr->stroke();
					//if ((wire->x == 0) && (wire->y < 0)) {
					if (w == 0) {
						// these wires have a component id == 1 (it is the start of the numerotation)
						cr->set_line_width(0.002*seff);
						cr->set_source_rgba(0.0, 0.0, 0.2, 1.0);
						cr->move_to(x2w(wire->x) + marker_size, y2h(wire->y));
						cr->arc(x2w(wire->x), y2h(wire->y) , marker_size, 0, 2*M_PI);
						cr->stroke();
					}
					// show activated wires
					double adcMax            = wire->pulse.get_adcMax();
					if (!wire->pulse.is_masked()) {
						if (zmin != zmax) {
							int ncolors = Palette.get_ncolors();
							double slope = (1.0*(ncolors-1))/(zmax-zmin);
							int color = floor(slope*(adcMax-zmin) + 0.0);
							//printf("zmin : %.0lf, zmax : %.0lf\n", zmin, zmax);
							//printf("color : %d\n", color);
							fColor rgb = Palette.get_color(color);
							cr->set_source_rgb(rgb.r, rgb.g, rgb.b);
						} else {
							fColor rgb = Palette.get_color(0);
							cr->set_source_rgb(rgb.r, rgb.g, rgb.b);
						}
						double marker_size = std::min(2.0*weff/(x_end-x_start), 2.0*heff/(y_end-y_start));
						cr->arc(x2w(wire->x), y2h(wire->y) , marker_size, 0, 2*M_PI);
						cr->fill();

						if (wire->pulse.belong_to_a_track()) {
							cr->set_source_rgb(1.0, 0.0, 1.0);
							cr->set_line_width(0.002*seff);
							cr->arc(x2w(wire->x), y2h(wire->y) , marker_size, 0, 2*M_PI);
							cr->stroke();
						}
					}
				}
			}
		}
	}
}

void Window::on_draw_test(const Cairo::RefPtr<Cairo::Context>& cr, int width, int height){
	cr->save();
	fColorPalette Palette(5, 1);	
	int ncolors = Palette.get_ncolors();
	fCanvas canvas(width, height, 0.0, 1.0*ncolors, 0.0, 1.0);
	canvas.define_coord_system(cr);
	// x coord to width
	auto x2w = [canvas] (double x) {
		return canvas.x2w(x);
	};
	// y coord to height
	auto y2h = [canvas] (double y) {
		return canvas.y2h(y);
	};
	for (int i = 0; i < ncolors; i++) {
		fColor rgb = Palette.get_color(i);
		cr->set_source_rgb(rgb.r, rgb.g, rgb.b);
		cr->set_line_width(0.01*canvas.get_seff());
		cr->move_to(x2w(1.0*i), y2h(0.0));
		cr->line_to(x2w(1.0*(i+1)), y2h(0.0));
		cr->line_to(x2w(1.0*(i+1)), y2h(1.0));
		cr->line_to(x2w(1.0*i), y2h(1.0));
		cr->close_path();
		//cr->stroke_preserve();
		cr->fill();
	}	
	canvas.do_not_draw_secondary_stick();
	canvas.draw_frame(cr);
	//canvas.set_title_size(0.6);
	canvas.draw_title(cr, "Example (test fColorPalette)");
	canvas.draw_xtitle(cr, "color");
	canvas.draw_ytitle(cr, "");
	cr->restore();
}

void Window::cairo_plot_waveform(const Cairo::RefPtr<Cairo::Context>& cr, int width, int height, AhdcWire* wire, std::string annotation){
	// Determine the min and the max of the data	
	std::vector<double> vy = wire->pulse.get_samples();
	if (NumberOfBins != (int) vy.size()) {
		return ;
	}
	std::vector<double> vx;
	for (int i = 0; i < NumberOfBins; i++){
		vx.push_back(samplingTime*i);
	}
	double xmin = vx[0], xmax = vx[0];
	double ymin = vy[0], ymax = vy[0];
	for (int i = 0; i < NumberOfBins; i++){
		xmin = (xmin < vx[i]) ? xmin : vx[i];
 		xmax = (xmax > vx[i]) ? xmax : vx[i];
		ymin = (ymin < vy[i]) ? ymin : vy[i];
		ymax = (ymax > vy[i]) ? ymax : vy[i];
	}
	fCanvas canvas(width, height, xmin, xmax, ymin, ymax);
	canvas.define_coord_system(cr);
	// canvas.draw_title(cr, "");
	canvas.draw_xtitle(cr, "time (ns)");
	canvas.draw_ytitle(cr, "adc");
	// x coord to width
	auto x2w = [canvas] (double x) {
		return canvas.x2w(x);
	};
	// y coord to height
	auto y2h = [canvas] (double y) {
		return canvas.y2h(y);
	};

	// draw frame and axis
	canvas.set_frame_line_width(0.005);
	canvas.draw_frame(cr); // can be placed here or at the end, the most important is to have defined `canvas.define_coord_system(cr);` before draw plots

	// ___________________________
	// Show decoded values
	// ___________________________
	//int binOffset = wire->pulse.get_binOffset();
	//double timeMax = wire->pulse.get_timeMax();
	double leadingEdgeTime = wire->pulse.get_leadingEdgeTime();
	//double calibratedTime = wire->pulse.get_calibratedTime();
	double timeOverThreshold = wire->pulse.get_timeOverThreshold();
	double adcMax = wire->pulse.get_adcMax();
	double adcOffset = wire->pulse.get_adcOffset();
	int wfType = wire->pulse.get_wfType();

	char buffer[200];
    sprintf(buffer, "ADC = %.0lf, PED = %.*lf, TIME = %.*lf, TOT = %.*lf, wfType = %d", adcMax, 2, adcOffset, 2, leadingEdgeTime, 2, timeOverThreshold, wfType); 
	canvas.draw_title(cr, buffer);

	int seff = canvas.get_seff();
	int heff = canvas.get_heff();
	int weff = canvas.get_weff();	

	// Display the layer ID
	cr->set_source_rgb(0.0, 0.0, 0.0);
	cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
	cr->set_font_size(seff*0.1);
	cr->move_to(weff*0.7, -heff*0.8);
	cr->show_text(annotation);

	std::vector<double> dash_on = {0.02*seff, 0.02*seff};
	std::vector<double> dash_off = {};
	cr->set_source_rgb(0.0, 0.0, 1.0);
	cr->set_line_width(0.01*seff);

	// Draw points : waveform
	int binOffsetInf = wire->pulse.get_binOffsetInf();
	int binOffsetSup = wire->pulse.get_binOffsetSup();

	// artifacts
	cr->move_to(x2w(vx[0]),y2h(vy[0]));
	for (int i = 1; i < binOffsetInf; i++) {
		cr->line_to(x2w(vx[i]),y2h(vy[i]));
	}
	cr->line_to(x2w(vx[binOffsetInf]),y2h(vy[binOffsetInf-1]));
	cr->line_to(x2w(vx[binOffsetInf]),y2h(vy[binOffsetInf]));
	cr->set_dash(dash_on, 0);
	cr->stroke();
	
	// signal
	cr->move_to(x2w(vx[binOffsetInf]),y2h(vy[binOffsetInf]));
	for (int i = binOffsetInf+1; i < binOffsetSup; i++) {
		// draw a line between points i and i-1
		cr->line_to(x2w(vx[i]),y2h(vy[i]));
	}
	cr->set_dash(dash_off, 0);
	cr->stroke();
	
	// artifacts
	cr->move_to(x2w(vx[binOffsetSup-1]),y2h(vy[binOffsetSup-1]));
	cr->line_to(x2w(vx[binOffsetSup-1]),y2h(vy[binOffsetSup]));
	for (int i = binOffsetSup; i < NumberOfBins; i++) {
		// draw a line between points i and i-1
		cr->line_to(x2w(vx[i]),y2h(vy[i]));
	}
	cr->set_dash(dash_on, 0);
	cr->stroke();
	cr->set_dash(dash_off, 0);
	
	// Display leadingEdgeTime
	cr->set_source_rgba(0.0, 0.0, 1.0, 0.6);
	cr->set_line_width(0.005*seff);
	cr->move_to(x2w(leadingEdgeTime),0);
	cr->line_to(x2w(leadingEdgeTime),-heff);
	cr->set_dash(dash_on, 0);
	cr->stroke();
	cr->set_dash(dash_off, 0);

	// // Display timeOverThreshold
	// cr->set_source_rgb(0.0, 0.7, 0.8); // cyan
	// cr->set_line_width(0.01*seff);
	// cr->move_to(x2w(leadingEdgeTime), y2h(adcOffset + adcMax*amplitudeFractionCFA));
	// cr->line_to(x2w(leadingEdgeTime + timeOverThreshold), y2h(adcOffset + adcMax*amplitudeFractionCFA));
	// cr->line_to(x2w(leadingEdgeTime + timeOverThreshold), 0);
	// //cr->line_to(x2w(leadingEdgeTime + timeOverThreshold), -heff);
	// cr->stroke();

	// // Display adcMax
	// //cr->set_source_rgb(0.8, 0.0, 0.8); // violet
	// cr->set_source_rgba(0.0, 0.0, 1.0, 0.6);
	// cr->set_line_width(0.005*seff);
	// cr->move_to(0,y2h(adcOffset + adcMax));
	// cr->line_to(weff, y2h(adcOffset + adcMax));
	// //cr->line_to(x2w(timeMax), y2h(adcOffset + adcMax));
	// //cr->line_to(x2w(timeMax), 0);
	// cr->set_dash(dash_on, 0);
	// cr->stroke();
	// cr->set_dash(dash_off, 0);

	// test
	add_reconstruction_details(cr, x2w, y2h, seff, heff, wire);

}

void Window::add_reconstruction_details(const Cairo::RefPtr<Cairo::Context>& cr, std::function<int(double)> x2w, std::function<int(double)> y2h, int seff, int heff, AhdcWire* wire) {
	std::vector<double> samples = wire->pulse.get_samples();
	if (NumberOfBins != (int) samples.size()) {
		return ;
	}

	// Limits
	int binOffsetInf = wire->pulse.get_binOffsetInf();
	int binOffsetSup = wire->pulse.get_binOffsetSup();

	// time axis
	std::vector<double> times(NumberOfBins);
	for (int i = 0; i < NumberOfBins; i++){
		times[i] = samplingTime*i;
	}

	// Find the maximun
	int binMax = 0;
	double smax = 0;
	for (int i = 0; i < NumberOfBins; i++) {
		if (samples[i] > smax) {
			smax = samples[i];
			binMax = i;
		}
	}

	// Find the minimum prior the maximum
	int binMin = binMax;
	double smin = smax;
	for (int i = binMax-1; i >= binOffsetInf; i--) {
		if (samples[i] < smin) {
			smin = samples[i];
			binMin = i;
		}
	}

	std::vector<double> fitColor = {1.0, 0.0, 0.0, 0.6};
	std::vector<double> sigColor = {0.2, 0.6, 0.2, 0.6};

	// Fit the minimun
	double adcMin = samples[binMin];
	double timeMin = times[binMin];
	if (binMin > binOffsetInf && binMin < NumberOfBins-1) {
		double A, B, C, xpeak, ypeak;
		std::vector<double> xx = {times[binMin-1], times[binMin], times[binMin+1]};
		std::vector<double> yy = {samples[binMin-1], samples[binMin], samples[binMin+1]};
		fitParabolic(xx, yy, A, B, C, xpeak, ypeak);
		// update
		adcMin = ypeak;
		timeMin = xpeak;

		// Draw points
		for (int i = 0; i < 3; i++){
			cr->set_source_rgba(fitColor[0], fitColor[1], fitColor[2], fitColor[3]);
			cr->arc(x2w(xx[i]), y2h(yy[i]) , 0.01*seff, 0, 2*M_PI);
			cr->fill();
		}
		// Draw fit
		int Npts = 100;
		double xdelta = 100;
		double xinf = xpeak - xdelta;
		double xsup = xpeak + xdelta;
		std::vector<double> px(Npts+1), py(Npts+1);
		for (int i = 0; i <= Npts; i++) {
			px[i] = xinf + i*(xsup-xinf)/Npts;
			py[i] = A*px[i]*px[i] + B*px[i] + C;
		} 
		cr->set_source_rgba(fitColor[0], fitColor[1], fitColor[2], fitColor[3]);
		cr->set_line_width(0.005*seff);
		cr->move_to(x2w(px[0]),y2h(py[0]));
		for (int i = 1; i <= Npts; i++) {
			cr->line_to(x2w(px[i]),y2h(py[i]));
		}
		cr->stroke();
	} else {
		cr->set_source_rgba(fitColor[0], fitColor[1], fitColor[2], fitColor[3]);
		cr->arc(x2w(timeMin), y2h(adcMin) , 0.01*seff, 0, 2*M_PI);
		cr->fill();
	}


	// Remove baseline
	std::vector<double> samplesCorr(NumberOfBins);
	for (int i = 0; i < NumberOfBins; i++) {
		double ti = times[i];
		if (ti < timeMin) {
			samplesCorr[i] = 0;
		} else {
			double value = samples[i] - adcMin;
			samplesCorr[i] = value > 0 ? value : 0;
		}
	}

	// Draw new signal
	{
		cr->set_source_rgba(sigColor[0], sigColor[1], sigColor[2], sigColor[3]);
		cr->set_line_width(0.01*seff);
		cr->move_to(x2w(times[0]),(samplesCorr[0]));
		for (int i = 1; i < NumberOfBins; i++) {
			cr->line_to(x2w(times[i]),y2h(samplesCorr[i]));
		}
		cr->stroke();
	}


	// Fit the maximun
	double adcMax = samplesCorr[binMax];
	double timeMax = times[binMax];
	if (binMax > 0 && binMax < binOffsetSup-1) {
		double A, B, C, xpeak, ypeak;
		std::vector<double> xx = {times[binMax-1], times[binMax], times[binMax+1]};
		std::vector<double> yy = {samplesCorr[binMax-1], samplesCorr[binMax], samplesCorr[binMax+1]};
		fitParabolic(xx, yy, A, B, C, xpeak, ypeak);
		// update
		adcMax = ypeak;
		timeMax = xpeak;
		
		// Draw points
		for (int i = 0; i < 3; i++){
			cr->set_source_rgba(fitColor[0], fitColor[1], fitColor[2], fitColor[3]);
			cr->arc(x2w(xx[i]), y2h(yy[i]) , 0.01*seff, 0, 2*M_PI);
			cr->fill();
		}
		// Draw fit
		int Npts = 100;
		double xdelta = 100;
		double xinf = xpeak - xdelta;
		double xsup = xpeak + xdelta;
		std::vector<double> px(Npts+1), py(Npts+1);
		for (int i = 0; i <= Npts; i++) {
			px[i] = xinf + i*(xsup-xinf)/Npts;
			py[i] = A*px[i]*px[i] + B*px[i] + C;
		} 
		cr->set_source_rgba(fitColor[0], fitColor[1], fitColor[2], fitColor[3]);
		cr->set_line_width(0.005*seff);
		cr->move_to(x2w(px[0]),y2h(py[0]));
		for (int i = 1; i <= Npts; i++) {
			cr->line_to(x2w(px[i]),y2h(py[i]));
		}
		cr->stroke();
	} else {
		cr->set_source_rgba(fitColor[0], fitColor[1], fitColor[2], fitColor[3]);
		cr->arc(x2w(timeMax), y2h(adcMax) , 0.01*seff, 0, 2*M_PI);
		cr->fill();
	}

	// Find time at half amplitude
	double threshold = 0.5*adcMax;
	double leadingEdgeTime = -999;
	for (int i = 0; i < binMax; i++) {
		if (samplesCorr[i] < threshold && samplesCorr[i+1] > threshold) {
			double slope = (samplesCorr[i+1] - samplesCorr[i])/(times[i+1]-times[i]);
			// threshold = slope*(t-ti) + ADC_i
			// ==> t = ti + (threshold-ADC_i)/slope;
			leadingEdgeTime = times[i] + (threshold-samplesCorr[i])/slope;
			break;
		}
	}

	
	if (wire->pulse.get_wfType() != 1) {
		// Display leadingEdgeTime
		std::vector<double> dash_on = {0.02*seff, 0.02*seff};
		std::vector<double> dash_off = {};
		cr->set_source_rgba(sigColor[0], sigColor[1], sigColor[2], 1.0);
		cr->set_line_width(0.005*seff);
		cr->move_to(x2w(leadingEdgeTime),0);
		cr->line_to(x2w(leadingEdgeTime),-heff);
		cr->set_dash(dash_on, 0);
		cr->stroke();
		cr->set_dash(dash_off, 0);

		// // Draw effetive amplitude
		// cr->set_source_rgba(sigColor[0], sigColor[1], sigColor[2], 1.0);
		// cr->set_line_width(0.005*seff);
		// cr->move_to(x2w(0),y2h(adcMax));
		// cr->line_to(x2w(timeMax),y2h(adcMax));
		// cr->set_dash(dash_on, 0);
		// cr->stroke();
		// cr->set_dash(dash_off, 0);
	}
	

	// // compute derivative
	// std::vector<double> vx(NumberOfBins), vy(NumberOfBins);
	// for (int i = 0; i < NumberOfBins; i++){
	// 	vx[i] = samplingTime*i;
	// 	if (i >= binOffsetInf && i <= binOffsetSup-2) {
	// 		vy[i] = (samples[i+1]-samples[i])/samplingTime;
	// 	} else {
	// 		vy[i] = 0;
	// 	}
	// }

	// // catch the moment the signal starts to grow
	// int binIncrease = 0;
	// for (int i = 0; i < NumberOfBins; i++){ 
	// 	if (vy[i] > 0) {
	// 		binIncrease = i;
	// 		break;
	// 	}
	// }

	// // overwrite the previous bin at 0
	// for (int i = 0; i < binIncrease; i++) {
	// 	vy[i] = 0;
	// }

	// // reconstitute the signal
	// double integral = 0;
	// std::vector<double> wf(NumberOfBins);
	// for (int i = 0; i < NumberOfBins; i ++) {
	// 	if (i > 0) {
	// 		integral += (vy[i-1] + vy[i])*(vx[i]-vx[i-1])/2;
	// 		wf[i] = integral;
	// 	} else {
	// 		wf[i] = 0;
	// 	}
	// }

	// cr->set_source_rgba(1.0, 0.0, 0.0, 0.6);
	// cr->set_line_width(0.01*seff);
	// cr->move_to(vx[0], wf[0]);
	// for (int i = 1; i < NumberOfBins; i++) {
	// 	cr->line_to(x2w(vx[i]),y2h(wf[i]));
	// }
	// cr->stroke();

}

// it is the beginning of add_reconstruction_details(...)
std::vector<double> Window::getSignalAfterBaseineSubtraction(AhdcWire * wire) {
	std::vector<double> samples = wire->pulse.get_samples();
	if (NumberOfBins != (int) samples.size()) {
		return {};
	}

	// Limits
	int binOffsetInf = wire->pulse.get_binOffsetInf();
	int binOffsetSup = wire->pulse.get_binOffsetSup();

	// time axis
	std::vector<double> times(NumberOfBins);
	for (int i = 0; i < NumberOfBins; i++){
		times[i] = samplingTime*i;
	}

	// Find the maximun
	int binMax = 0;
	double smax = 0;
	for (int i = 0; i < NumberOfBins; i++) {
		if (samples[i] > smax) {
			smax = samples[i];
			binMax = i;
		}
	}

	// Find the minimum prior the maximum
	int binMin = binMax;
	double smin = smax;
	for (int i = binMax-1; i >= binOffsetInf; i--) {
		if (samples[i] < smin) {
			smin = samples[i];
			binMin = i;
		}
	}

	std::vector<double> fitColor = {1.0, 0.0, 0.0, 0.6};
	std::vector<double> sigColor = {0.2, 0.6, 0.2, 0.6};

	// Fit the minimun
	double adcMin = samples[binMin];
	double timeMin = times[binMin];
	if (binMin > binOffsetInf && binMin < NumberOfBins-1) {
		double A, B, C, xpeak, ypeak;
		std::vector<double> xx = {times[binMin-1], times[binMin], times[binMin+1]};
		std::vector<double> yy = {samples[binMin-1], samples[binMin], samples[binMin+1]};
		fitParabolic(xx, yy, A, B, C, xpeak, ypeak);
		// update
		adcMin = ypeak;
		timeMin = xpeak;

	}


	// Remove baseline
	std::vector<double> samplesCorr(NumberOfBins);
	for (int i = 0; i < NumberOfBins; i++) {
		double ti = times[i];
		if (ti < timeMin) {
			samplesCorr[i] = 0;
		} else {
			double value = samples[i] - adcMin;
			samplesCorr[i] = value > 0 ? value : 0;
		}
	}

	return samplesCorr;
}


void Window::cairo_plot_waveform_derivative(const Cairo::RefPtr<Cairo::Context>& cr, int width, int height, AhdcWire* wire, std::string annotation){

	std::vector<double> samples = wire->pulse.get_samples();

	int binOffsetInf = wire->pulse.get_binOffsetInf();
	int binOffsetSup = wire->pulse.get_binOffsetSup();

	std::vector<double> vx(NumberOfBins), vy(NumberOfBins);
	for (int i = 0; i < NumberOfBins; i++){
		vx[i] = samplingTime*i;
		if (i >= binOffsetInf && i <= binOffsetSup-2) {
			vy[i] = (samples[i+1]-samples[i])/samplingTime;
		} else {
			vy[i] = 0;
		}
	}


	double xmin = vx[0], xmax = vx[0];
	double ymin = vy[0], ymax = vy[0];
	for (int i = 0; i < NumberOfBins; i++){
		xmin = (xmin < vx[i]) ? xmin : vx[i];
 		xmax = (xmax > vx[i]) ? xmax : vx[i];
		ymin = (ymin < vy[i]) ? ymin : vy[i];
		ymax = (ymax > vy[i]) ? ymax : vy[i];
	}

	// Renormalisation
	double factor = 100/ymax;
	ymax *= factor;
	ymin *= factor;
	for (int i = 0; i < NumberOfBins; i++){
		vy[i] *= factor;
	}

	fCanvas canvas(width, height, xmin, xmax, ymin, ymax);
	canvas.define_coord_system(cr);
	// canvas.draw_title(cr, "");
	canvas.draw_xtitle(cr, "time (ns)");
	canvas.draw_ytitle(cr, "adc/ns");
	// x coord to width
	auto x2w = [canvas] (double x) {
		return canvas.x2w(x);
	};
	// y coord to height
	auto y2h = [canvas] (double y) {
		return canvas.y2h(y);
	};

	// draw frame and axis
	canvas.set_frame_line_width(0.005);
	canvas.draw_frame(cr); // can be placed here or at the end, the most important is to have defined `canvas.define_coord_system(cr);` before draw plots

	int seff = canvas.get_seff();
	int heff = canvas.get_heff();
	int weff = canvas.get_weff();

	// Display the layer ID
	cr->set_source_rgb(0.0, 0.0, 0.0);
	cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
	cr->set_font_size(seff*0.1);
	cr->move_to(weff*0.7, -heff*0.8);
	cr->show_text(annotation);


	// Draw points : waveform
	cr->set_source_rgb(0.0, 0.0, 1.0);
	cr->set_line_width(0.01*seff);
	cr->move_to(x2w(vx[0]),y2h(vy[0]));
	for (int i = 1; i < NumberOfBins; i++) {
		// draw a line between points i and i-1
		cr->line_to(x2w(vx[i]),y2h(vy[i]));
	}
	cr->stroke();


	// parabolic fit
	int binMax = 0;
	double max = vy[0]; // overwrite
	for (int i = 0; i < (int) vx.size(); i++) {
		if (samples[i] > 0 && vy[i] > max) {
			binMax = i;
			max = vy[i];
		}
			
	}
	if (binMax > 0 && binMax < (int) vx.size() -1) {
		double A, B, C, xpeak, ypeak;
		std::vector<double> xx = {vx[binMax-1], vx[binMax], vx[binMax+1]};
		std::vector<double> yy = {vy[binMax-1], vy[binMax], vy[binMax+1]};
		fitParabolic(xx, yy, A, B, C, xpeak, ypeak);

		printf("A : %lf, B : %lf, C : %lf, xp : %lf, yp : %lf\n", A, B, C, xpeak, ypeak);
		char buffer[200];
		sprintf(buffer, "Signal derivative, peak location = %.*lf", 2, xpeak); 
		canvas.draw_title(cr, buffer);

		for (int i = 0; i < 3; i++){
			cr->set_source_rgba(1.0, 0.0, 0.0, 0.6);
			cr->arc(x2w(xx[i]), y2h(yy[i]) , 0.01*seff, 0, 2*M_PI);
			cr->fill();
		}

		// Draw
		int Npts = 100;
		double xdelta = 100;
		double xinf = xpeak - xdelta;
		double xsup = xpeak + xdelta;
		std::vector<double> px(Npts+1), py(Npts+1);
		for (int i = 0; i <= Npts; i++) {
			px[i] = xinf + i*(xsup-xinf)/Npts;
			py[i] = A*px[i]*px[i] + B*px[i] + C;
		} 
		cr->set_source_rgba(1.0, 0.0, 0.0, 0.6);
		cr->set_line_width(0.005*seff);
		cr->move_to(x2w(px[0]),y2h(py[0]));
		for (int i = 1; i <= Npts; i++) {
			// draw a line between points i and i-1
			cr->line_to(x2w(px[i]),y2h(py[i]));
		}
		cr->stroke();

	}

}

void Window::cairo_plot_waveform_incrementation(const Cairo::RefPtr<Cairo::Context>& cr, int width, int height, AhdcWire* wire, std::string annotation){

	std::vector<double> samples = wire->pulse.get_samples();

	int binOffsetInf = wire->pulse.get_binOffsetInf();
	int binOffsetSup = wire->pulse.get_binOffsetSup();

	std::vector<double> vx(NumberOfBins), vy(NumberOfBins);
	for (int i = 0; i < NumberOfBins; i++){
		vx[i] = samplingTime*i;
		if (i >= binOffsetInf && i <= binOffsetSup-2) {
			vy[i] = 100.0*(samples[i+1]-samples[i])/samples[i];
		} else {
			vy[i] = 0;
		}
	}


	double xmin = vx[0], xmax = vx[0];
	double ymin = vy[0], ymax = vy[0];
	for (int i = 0; i < NumberOfBins; i++){
		xmin = (xmin < vx[i]) ? xmin : vx[i];
 		xmax = (xmax > vx[i]) ? xmax : vx[i];
		ymin = (ymin < vy[i]) ? ymin : vy[i];
		ymax = (ymax > vy[i]) ? ymax : vy[i];
	}

	fCanvas canvas(width, height, xmin, xmax, ymin, ymax);
	canvas.define_coord_system(cr);
	// canvas.draw_title(cr, "");
	canvas.draw_xtitle(cr, "time (ns)");
	canvas.draw_ytitle(cr, "Percentage [%]");
	// x coord to width
	auto x2w = [canvas] (double x) {
		return canvas.x2w(x);
	};
	// y coord to height
	auto y2h = [canvas] (double y) {
		return canvas.y2h(y);
	};

	// draw frame and axis
	canvas.set_frame_line_width(0.005);
	canvas.draw_frame(cr); // can be placed here or at the end, the most important is to have defined `canvas.define_coord_system(cr);` before draw plots

	int seff = canvas.get_seff();
	int heff = canvas.get_heff();
	int weff = canvas.get_weff();

	// Display the layer ID
	cr->set_source_rgb(0.0, 0.0, 0.0);
	cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
	cr->set_font_size(seff*0.1);
	cr->move_to(weff*0.7, -heff*0.8);
	cr->show_text(annotation);


	// Draw points : waveform
	cr->set_source_rgb(0.0, 0.0, 1.0);
	cr->set_line_width(0.01*seff);
	cr->move_to(x2w(vx[0]),y2h(vy[0]));
	for (int i = 1; i < NumberOfBins; i++) {
		// draw a line between points i and i-1
		cr->line_to(x2w(vx[i]),y2h(vy[i]));
	}
	cr->stroke();


	// parabolic fit
	int binMax = 0;
	double max = vy[0]; // overwrite
	for (int i = 0; i < (int) vx.size(); i++) {
		if (samples[i] > 0 && vy[i] > max) {
			binMax = i;
			max = vy[i];
		}
			
	}
	if (binMax > 0 && binMax < (int) vx.size() -1) {
		double A, B, C, xpeak, ypeak;
		std::vector<double> xx = {vx[binMax-1], vx[binMax], vx[binMax+1]};
		std::vector<double> yy = {vy[binMax-1], vy[binMax], vy[binMax+1]};
		fitParabolic(xx, yy, A, B, C, xpeak, ypeak);

		printf("A : %lf, B : %lf, C : %lf, xp : %lf, yp : %lf\n", A, B, C, xpeak, ypeak);
		char buffer[200];
		sprintf(buffer, "100*s[i+1]-s[i])/s[i], peak location = %.*lf", 2, xpeak); 
		canvas.draw_title(cr, buffer);

		for (int i = 0; i < 3; i++){
			cr->set_source_rgba(1.0, 0.0, 0.0, 0.6);
			cr->arc(x2w(xx[i]), y2h(yy[i]) , 0.01*seff, 0, 2*M_PI);
			cr->fill();
		}

		// Draw
		int Npts = 100;
		double xdelta = 100;
		double xinf = xpeak - xdelta;
		double xsup = xpeak + xdelta;
		std::vector<double> px(Npts+1), py(Npts+1);
		for (int i = 0; i <= Npts; i++) {
			px[i] = xinf + i*(xsup-xinf)/Npts;
			py[i] = A*px[i]*px[i] + B*px[i] + C;
		} 
		cr->set_source_rgba(1.0, 0.0, 0.0, 0.6);
		cr->set_line_width(0.005*seff);
		cr->move_to(x2w(px[0]),y2h(py[0]));
		for (int i = 1; i <= Npts; i++) {
			// draw a line between points i and i-1
			cr->line_to(x2w(px[i]),y2h(py[i]));
		}
		cr->stroke();

	}

}

void Window::fitParabolic(const std::vector<double> & x, const std::vector<double> & y, double & A, double & B, double & C, double & xpeak, double & ypeak) {
	if (x.size() == y.size() && x.size() ==3) {
		double y1 = y[0];
		double y2 = y[1];
		double y3 = y[2];
		double x1 = x[0];
		double x2 = x[1];
		double x3 = x[2];
		double denom = (x1 - x2) * (x1 - x3) * (x2 - x3);
		A = (x3 * (y2 - y1) + x2 * (y1 - y3) + x1 * (y3 - y2)) / denom;
		B = (x3 * x3 * (y1 - y2) + x2 * x2 * (y3 - y1) + x1 * x1 * (y2 - y3)) / denom;
		C = (x2 * x3 * (x2 - x3) * y1 + x3 * x1 * (x3 - x1) * y2 + x1 * x2 * (x1 - x2) * y3) / denom;
		xpeak = -B / (2 * A);
		ypeak = C - B * B / (4 * A);
	}
}

void Window::show_signal_debug_information(AhdcWire* wire, int layer, int component) {
	auto window = Gtk::make_managed<Gtk::Window>();
	window->set_expand();
	char title[50];
	sprintf(title, "L %d W %d", layer, component);
	window->set_title(title);
	auto m_TextView = Gtk::make_managed<Gtk::TextView>();
	m_TextView->set_wrap_mode(Gtk::WrapMode::WORD);
	window->set_child(*m_TextView);
	auto m_refTextBuffer = Gtk::TextBuffer::create();
	std::string str = wire->pulse.get_str();
	m_refTextBuffer->set_text(str.c_str());
	m_TextView->set_buffer(m_refTextBuffer);
	window->show();
}

bool Window::dataEventAction(int event_number) {

	// advance with the button next or run : do not provide an argument
	if (event_number < 0) {
		if (!hipo_reader.next()) return false;
	} else {
		if (!hipo_reader.gotoEvent(event_number-1)) return false; // numerotation start at 0
	}
	//////////////
	// Routine
	//////////////
	{
		hipo_reader.read(hipo_event);
		hipo_event.getStructure(adcBank);
		hipo_event.getStructure(wfBank);
		hipo_event.getStructure(trackBank);
		hipo_event.getStructure(hitBank);
		hipo_event.getStructure(recEventBank);
		hipo_event.getStructure(runBank);
		if (event_number < 0) {
			hipo_nEvent++;
		} else {
			hipo_nEvent = event_number;
		}
		// loop over hits
		clearAhdcData();
		seed_waveform_view = 0;
        //ntracks = trackBank.getRows();

		// load CCDB
		if (hipo_nEvent == 1) {
			int runNumber = runBank.getInt("run", 0);
			ahdcConstants.setRunNumber(runNumber);
			ahdcConstants.loadConstants();
		}
		double startTime = recEventBank.getFloat("startTime", 0);

		nWF = 0;
		for (int col = 0; col < wfBank.getRows(); col++){
			int sector = wfBank.getInt("sector", col);	
			int layer = wfBank.getInt("layer", col);
			int component = wfBank.getInt("component", col);
            int binOffsetInf = wfBank.getInt("time", col);
            std::vector<double> samples(NumberOfBins);
			std::vector<double> xb(4), yb(4);
			int binOffsetSup = NumberOfBins;
			std::string str = "Samples : ";
            for (int bin=0; bin < NumberOfBins; bin++){
				if (bin < binOffsetInf) {
					samples[bin] = 0.0;
				} else {
					std::string binName = "s";
					binName += std::to_string(bin-binOffsetInf+1);
					short value = wfBank.getInt(binName.c_str(), col);
                	samples[bin] = value;
					str += std::to_string(value);
					str += " , ";
					if (bin < binOffsetInf + 4) {
						xb[bin-binOffsetInf] = bin-binOffsetInf;
						yb[bin-binOffsetInf] = value;
					}
					// determine binOffsetSup
					if (value == 0 && samples[bin-1] == 0 && binOffsetSup == NumberOfBins) {
						binOffsetSup = bin-1;
					}
				}
            }
			str += "\n";
			// << determine binOffsetSup
			//int binOffsetSup = NumberOfBins;
			// for (int bin=NumberOfBins-1; bin >= 0; bin--){
            //     std::string binName = "s" + std::__cxx11::to_string(bin+1);
            //     short value = wfBank.getInt(binName.c_str(), col);
            //     if (value != 0) {
			// 		binOffsetSup = bin+1;
			// 		break;
			// 	}
            // }
			// >> end determine binOffsetSup
			std::vector<double> baseline = linear_regression(xb, yb);
			// fill histograms
			double factor = 1.0; // if == samplingTime, (the unit in bin number)
			double timeMax = this->adcBank.getFloat("time", col)/factor;
            double leadingEdgeTime = this->adcBank.getFloat("leadingEdgeTime", col)/factor;
            double timeOverThreshold = this->adcBank.getFloat("timeOverThreshold", col)/factor;
            double constantFractionTime = this->adcBank.getFloat("constantFractionTime", col)/factor;
            double adcMax = this->adcBank.getInt("ADC", col); // expected adcMax without adcOffset
            double adcOffset = this->adcBank.getFloat("ped", col);
            double integral = this->adcBank.getInt("integral", col);
            int wfType = this->adcBank.getInt("wfType", col);
			double t0 = ahdcConstants.get_t0(1, layer, component).t0;
			double calibratedTime = leadingEdgeTime -t0 - startTime;
			// remove fineTimeStampCorrection
            long timestamp = wfBank.getLong("timestamp", col);
            timestamp = timestamp & 0x00000007;
            double timeCorrection = (timestamp + 0.5)*8.0;
            leadingEdgeTime -= timeCorrection;
			char formatted_text[200];
			sprintf(formatted_text, "wfType : %d \namplitude : %lf \npedestal: %lf \nleadingEdgeTime : %lf \ncalibratedTime : %lf \ntimeOverThreshold : %lf\nbinOffset : %d", wfType, adcMax, adcOffset, leadingEdgeTime, calibratedTime, timeOverThreshold, binOffsetInf);
			str += formatted_text;
            ///////////////////
            AhdcWire *wire = ahdc->GetSector(sector-1)->GetSuperLayer((layer/10)-1)->GetLayer((layer%10)-1)->GetWire(component-1);	
            wire->pulse.triggered();
            wire->pulse.set_adcMax(adcMax);
            wire->pulse.set_adcOffset(adcOffset);
			wire->pulse.set_baselineConstant(baseline[0]);
			wire->pulse.set_baselineSlope(baseline[1]);
            wire->pulse.set_integral(integral);
            wire->pulse.set_timeMax(timeMax);
            wire->pulse.set_leadingEdgeTime(leadingEdgeTime);
            wire->pulse.set_timeOverThreshold(timeOverThreshold);
            wire->pulse.set_constantFractionTime(constantFractionTime);
            wire->pulse.set_binOffsetInf(binOffsetInf);
            wire->pulse.set_samples(samples);
			wire->pulse.set_str(str);
            wire->pulse.set_wfType(wfType);
			wire->pulse.set_calibratedTime(calibratedTime);
			wire->pulse.set_binOffsetSup(binOffsetSup);
            bool status = update_cut_flag(wire);
            wire->pulse.set_status(status);
            if (status) {
					hist1d_adcMax.fill(adcMax);
					hist1d_leadingEdgeTime.fill(leadingEdgeTime);
					hist1d_timeOverThreshold.fill(timeOverThreshold);
					hist1d_timeMax.fill(timeMax);
					hist1d_adcOffset.fill(adcOffset);
					hist1d_calibratedTime.fill(calibratedTime);
					hist2d_occupancy.fill(component, layer2number(layer));
                    // ????
                    wire->occ += 1;
                    nWF++;
			}
		}

		// Look at hits belonging to reconstructed tracks
		ntracks = 0;
		//if (flag_wfType_event_with_tracks && trackBank.getRows() == 0) return true;
		for (int t = 0; t < trackBank.getRows(); t++) {
			//int nhits = trackBank.getInt("n_hits", t);
			//double chi2 = trackBank.getFloat("chi2", t);
			//if (nhits < 7 || chi2 < 0 || chi2 > 4) continue;
			int trackid = trackBank.getInt("trackid", t);
			
			if (flag_wfType_event_with_tracks && flag_wfType_event_hits_in_all_layers && !this->hasAHitOnAllLayers(trackid, hitBank)) continue;
			if (flag_wfType_event_with_tracks && flag_wfType_event_hits_in_all_superlayers && !this->hasAHitOnAllSuperlayers(trackid, hitBank)) continue;
			
			ntracks++;
			for (int h = 0; h < hitBank.getRows(); h++) {
				if (hitBank.getInt("trackid", h) == trackid) {
					int col = hitBank.getShort("id", h) - 1;
					int sector = wfBank.getInt("sector", col);	
					int layer = wfBank.getInt("layer", col);
					int component = wfBank.getInt("component", col);
					AhdcWire *wire = ahdc->GetSector(sector-1)->GetSuperLayer((layer/10)-1)->GetLayer((layer%10)-1)->GetWire(component-1);
					wire->pulse.set_belong_to_a_track(true);
				}
			}
		}

		// Update drawings
        update_gui();
		return true;
	}

}

void Window::drawWaveforms(bool button_next_waveform_view_clicked) {
	Grid_waveforms.remove_column(2);
    Grid_waveforms.remove_column(1);
	
	int num = 0;
    for (int k = 0; k < 576 && num < 8; k++) {
		int index = (seed_waveform_view + k) % 576;
		int sector, layer, component;
		wire2slc(index, sector, layer, component);
		int s  = sector - 1;
		int sl = (layer / 10) - 1;
		int l  = (layer % 10) - 1;
		int w  = component - 1;

		AhdcWire* wire = ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetWire(w);
		if (wire->pulse.is_masked()) continue;

		int col = (num % 2) + 1;
		int row = (num / 2) + 1;

		std::string label = "L" + std::to_string(10*(sl+1) + (l+1)) + " W" + std::to_string(w+1);

		auto area = Gtk::make_managed<Gtk::DrawingArea>();
		area->set_hexpand(true);
		area->set_vexpand(true);
		area->set_content_width(200);
		area->set_content_height(120);
		area->set_draw_func([this, wire, label](const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
			cairo_plot_waveform(cr, width, height, wire, label.c_str());
		});
		Grid_waveforms.attach(*area, col, row);
		if (num == 7 && button_next_waveform_view_clicked) {
			seed_waveform_view = index+1;
		}
		num++;		
    }
}

void Window::drawWaveformsPerLayer() {
	Grid_waveformsPerLayer.remove_column(4);
	Grid_waveformsPerLayer.remove_column(3);
	Grid_waveformsPerLayer.remove_column(2);
	Grid_waveformsPerLayer.remove_column(1);
	for (int s = 0; s < ahdc->GetNumberOfSectors(); s++) {
		for (int sl = 0; sl < ahdc->GetSector(s)->GetNumberOfSuperLayers(); sl++){
			for (int l = 0; l < ahdc->GetSector(s)->GetSuperLayer(sl)->GetNumberOfLayers(); l++){
				AhdcLayer* layer = ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l);
				std::vector<double> sum_samples(NumberOfBins, 0.0); // sum of signals per layer
				double ymin = 0, ymax = 0;
				int nhits = 0;
				for (int w = 0; w < layer->GetNumberOfWires(); w++){
					AhdcWire* wire = layer->GetWire(w);
					//double adcMax  = wire->pulse.get_adcMax();
					if (!wire->pulse.is_masked()) {
						nhits++;
						std::vector<double> samples = wire->pulse.get_samples();
						for (int i = 0; i < NumberOfBins; i++) {
							double value = samples[i];
							sum_samples[i] = sum_samples[i] + value;
							ymin = (ymin < value) ? ymin : value;
							ymax = (ymax > value) ? ymax : value;
						}
					}
				}
				// normalisation
				if (nhits > 0) {
					for (int i = 0; i < NumberOfBins; i++) {
						sum_samples[i] = sum_samples[i]/nhits;
					}
				}
				// define layer name
				char buffer[50];
				sprintf(buffer, "Layer %d", 10*(sl+1) + (l+1));
				// Drawings
				auto button = Gtk::make_managed<Gtk::Button>();
				auto area = Gtk::make_managed<Gtk::DrawingArea>();
				auto draw_function = [this, sl, l, layer, ymin, ymax, sum_samples, nhits, buffer] (const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) { // lambda function
					// Define main canvas
					fCanvas canvas(width, height, 0, samplingTime*(NumberOfBins-1), ymin, ymax);
					canvas.set_frame_line_width(0.005);
					canvas.define_coord_system(cr);
					canvas.draw_title(cr, "");
					canvas.draw_xtitle(cr, "time (ns)");
					canvas.draw_ytitle(cr, "adc");
					// x coord to width
					auto x2w = [canvas] (double x) {
						return canvas.x2w(x);
					};
					// y coord to height
					auto y2h = [canvas] (double y) {
						return canvas.y2h(y);
					};
					int seff = canvas.get_seff();
					int heff = canvas.get_heff();
					int weff = canvas.get_weff();
					// Draw each signals
					int nth = 0;
					for (int w = 0; w < layer->GetNumberOfWires(); w++){
						AhdcWire* wire = layer->GetWire(w);
						//double adcMax  = wire->pulse.get_adcMax();
						if (!wire->pulse.is_masked()) {
							std::vector<double> samples = wire->pulse.get_samples();
							double r1 = 0.0, g1 = 0.0, b1 = 1.0;
							double r2 = 0.0, g2 = 1.0, b2 = 0.0;
							double t = (1.0*nth)/nhits;
							double r = (1-t)*r1 + t*r2;
							double g = (1-t)*g1 + t*g2;
							double b = (1-t)*b1 + t*b2;
							cr->set_source_rgb(r, g, b);
							cr->set_line_width(0.005*seff);
							cr->move_to(x2w(0),y2h(samples[0]));
							for (int i = 1; i < NumberOfBins; i++) {
								// draw a line between points i and i-1
								cr->line_to(x2w(samplingTime*i),y2h(samples[i]));
							}
							cr->stroke();
							nth++;
						}
					}
					// draw the sum of signals
					// cr->set_source_rgb(1.0, 0.0, 0.0);
					// cr->set_line_width(0.005*seff);
					// cr->move_to(x2w(0),y2h(sum_samples[0]));
					// for (int i = 1; i < NumberOfBins; i++) {
					// 	// draw a line between points i and i-1
					// 	cr->line_to(x2w(samplingTime*i),y2h(sum_samples[i]));
					// }
					// cr->stroke();
					// draw frame and axis
					canvas.set_frame_line_width(0.005);
					canvas.draw_frame(cr);
					// add layer name
					cr->set_source_rgb(0.0, 0.0, 0.0);
					cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
					cr->set_font_size(0.6*canvas.get_top_margin());
					Cairo::TextExtents te;
					cr->get_text_extents(buffer, te);
					cr->move_to(0.5*weff - 0.5*te.width, -heff-0.2*canvas.get_top_margin());
					cr->show_text(buffer);
				};
				area->set_draw_func(draw_function);
				button->set_child(*area);
				button->signal_clicked().connect([this, draw_function, buffer] () -> void {
							auto window = Gtk::make_managed<Gtk::Window>();
							window->set_title("");
							window->set_default_size(800, 600);
							auto area_bis = Gtk::make_managed<Gtk::DrawingArea>();
							area_bis->set_draw_func(draw_function);
							// event controller
							area_bis->set_name(buffer);
							renderers[buffer] = draw_function;
							auto secondary_mouse_click = Gtk::GestureClick::create();
							secondary_mouse_click->set_button(GDK_BUTTON_SECONDARY);
							secondary_mouse_click->signal_pressed().connect([this, secondary_mouse_click] (int, double, double) -> void {
								auto widget = secondary_mouse_click->get_widget();
								std::string name = widget->get_name();
								int width = widget->get_width();
								int height = widget->get_height();
								std::cout << "Widget name : " << name << std::endl;
								ask_user_confirmation_to_save_as_pdf(name, width, height);
							});
							area_bis->add_controller(secondary_mouse_click);
							// show window
							window->set_child(*area_bis);
							window->show();
						});
				int num_layer = 10*(sl+1) + (l+1);
				int index = -1;
				switch (num_layer) {
					case 11 :
						index = 0;
						break;
					case 21 :
						index = 1;
						break;
					case 22 : 
						index = 2;
						break;
					case 31 : 
						index = 3;
						break;
					case 32 :
						index = 4;
						break;
					case 41 :
						index = 5;
						break;
					case 42 :
						index = 6;
						break;
					case 51 : 
						index = 7;
						break;
					default :
						index = -1;
				}
				int row = (index / 4) + 1 ;
				int col = (index % 4) + 1;
				Grid_waveformsPerLayer.attach(*button, col, row);
			}
		}
	}	
	// end
	Grid_waveformsPerLayer.queue_draw();
}

void Window::drawHistograms() {
	Grid_histograms.remove_column(3);
	Grid_histograms.remove_column(2);
	Grid_histograms.remove_column(1);
	// area 1 : hist1d_adcMax
	auto button1 = Gtk::make_managed<Gtk::Button>();
	auto area1 = Gtk::make_managed<Gtk::DrawingArea>();
	button1->set_child(*area1);
	auto draw_function1 = [this] (const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
		this->hist1d_adcMax.set_fill_color({0.251, 1, 0.788}); // green
		this->hist1d_adcMax.draw_with_cairo(cr, width, height);
	};
	area1->set_draw_func(draw_function1);
	button1->signal_clicked().connect([this, draw_function1] () -> void {
				auto window = Gtk::make_managed<Gtk::Window>();
				window->set_title("");
				window->set_default_size(800,600);
				auto area1_bis = Gtk::make_managed<Gtk::DrawingArea>();
				area1_bis->set_draw_func(draw_function1);
				window->set_child(*area1_bis);
				window->show();
			});
	Grid_histograms.attach(*button1,1,1);

	// area 5 : hist1d_adcOffset
	auto button5 = Gtk::make_managed<Gtk::Button>();
	auto area5 = Gtk::make_managed<Gtk::DrawingArea>();
	button5->set_child(*area5);
	auto draw_function5 = [this] (const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
		this->hist1d_adcOffset.set_fill_color({0.969, 0.78, 0.494}); // orange
		this->hist1d_adcOffset.draw_with_cairo(cr, width, height);
	};
	area5->set_draw_func(draw_function5);
	button5->signal_clicked().connect([this, draw_function5] () -> void {
				auto window = Gtk::make_managed<Gtk::Window>();
				window->set_title("");
				window->set_default_size(800,600);
				auto area5_bis = Gtk::make_managed<Gtk::DrawingArea>();
				area5_bis->set_draw_func(draw_function5);
				window->set_child(*area5_bis);
				window->show();
			});
	Grid_histograms.attach(*button5,2,1);
	// area 2 : hist1d_leadindEdgeTime
	auto button2 = Gtk::make_managed<Gtk::Button>();
	auto area2 = Gtk::make_managed<Gtk::DrawingArea>();
	button2->set_child(*area2);
	auto draw_function2 = [this] (const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
		this->hist1d_leadingEdgeTime.set_fill_color({0.961, 0.953, 0.608}); // yellow
		this->hist1d_leadingEdgeTime.draw_with_cairo(cr, width, height);
	};
	area2->set_draw_func(draw_function2);
	button2->signal_clicked().connect([this, draw_function2] () -> void {
				auto window = Gtk::make_managed<Gtk::Window>();
				window->set_title("");
				window->set_default_size(800,600);
				auto area2_bis = Gtk::make_managed<Gtk::DrawingArea>();
				area2_bis->set_draw_func(draw_function2);
				window->set_child(*area2_bis);
				window->show();
			});
	Grid_histograms.attach(*button2,3,1);
	// area 3 : hist1d_timeOverThreshold
	auto button3 = Gtk::make_managed<Gtk::Button>();
	auto area3 = Gtk::make_managed<Gtk::DrawingArea>();
	button3->set_child(*area3);
	auto draw_function3 = [this] (const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
		this->hist1d_timeOverThreshold.set_fill_color({0.922, 0.435, 0.647}); // pink (rose)
		this->hist1d_timeOverThreshold.draw_with_cairo(cr, width, height);
	};
	area3->set_draw_func(draw_function3);
	button3->signal_clicked().connect([this, draw_function3] () -> void {
				auto window = Gtk::make_managed<Gtk::Window>();
				window->set_title("");
				window->set_default_size(800,600);
				auto area3_bis = Gtk::make_managed<Gtk::DrawingArea>();
				area3_bis->set_draw_func(draw_function3);
				window->set_child(*area3_bis);
				window->show();
			});
	Grid_histograms.attach(*button3,1,2);
	// area 4 : hist1d_timeMax
	auto button4 = Gtk::make_managed<Gtk::Button>();
	auto area4 = Gtk::make_managed<Gtk::DrawingArea>();
	button4->set_child(*area4);
	auto draw_function4 = [this] (const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
		this->hist1d_timeMax.set_fill_color({0.431, 0.765, 0.922}); // blue
		this->hist1d_timeMax.draw_with_cairo(cr, width, height);
	};
	area4->set_draw_func(draw_function4);
	button4->signal_clicked().connect([this, draw_function4] () -> void {
				auto window = Gtk::make_managed<Gtk::Window>();
				window->set_title("");
				window->set_default_size(800,600);
				auto area4_bis = Gtk::make_managed<Gtk::DrawingArea>();
				area4_bis->set_draw_func(draw_function4);
				window->set_child(*area4_bis);
				window->show();
			});
	Grid_histograms.attach(*button4,2,2);
	// area 6 : hist1d_calibratedTime
	auto button6 = Gtk::make_managed<Gtk::Button>();
	auto area6 = Gtk::make_managed<Gtk::DrawingArea>();
	button6->set_child(*area6);
	auto draw_function6 = [this] (const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
		this->hist1d_calibratedTime.set_fill_color({0.855, 0.6, 0.969}); // violet
		this->hist1d_calibratedTime.draw_with_cairo(cr, width, height);
	};
	area6->set_draw_func(draw_function6);
	button6->signal_clicked().connect([this, draw_function6] () -> void {
				auto window = Gtk::make_managed<Gtk::Window>();
				window->set_title("");
				window->set_default_size(800,600);
				auto area6_bis = Gtk::make_managed<Gtk::DrawingArea>();
				area6_bis->set_draw_func(draw_function6);
				window->set_child(*area6_bis);
				window->show();
			});
	Grid_histograms.attach(*button6,3,2);
	Grid_histograms.queue_draw();
}

AhdcWire* Window::get_wire_on_mouse_clicked(int n_press, double x, double y, int & layer, int & component) {
	// ************ This portion of code must correspond to the one of on_draw_event !!! ***************
	int width = DrawingArea_event.get_width();
	int height = DrawingArea_event.get_height();
	fCanvas canvas(width, height, -80, 80, -80, 80);
	int window_size = std::min(width,height);
	canvas.set_top_margin(0.05*window_size);
	canvas.set_bottom_margin(0.05*window_size);
	canvas.set_left_margin(0.05*window_size);
	//canvas.set_right_margin(0.05*window_size);
	canvas.set_right_margin(0.15*window_size);
	canvas.set_frame_line_width(0.005);
	canvas.set_stick_width(0.002);
	canvas.set_label_size(0.5);
	canvas.set_title_size(0.6);
	canvas.set_x_start(-80);
	canvas.set_x_end(80);
	canvas.set_y_start(-80);
	canvas.set_y_end(80);
	// **********************             end of the portion of code     *******************************
	auto x2w = [canvas] (double x) {
		return canvas.x2w(x);
	};
	auto y2h = [canvas] (double y) {
		return canvas.y2h(y);
	};
	auto w2x = [canvas] (double w) {
		return canvas.w2x(w);
	};
	auto h2y = [canvas] (double h) {
		return canvas.h2y(h);
	};	
	//printf("n_press : %d, x : %lf, y : %lf\n", n_press, x, y); // x and y coord in widget allocation coordinates
	double w = x - canvas.get_left_margin(); // due to the effect of fCanvas::define_coord_system()
	double h = y - canvas.get_top_margin() - canvas.get_heff(); // due to the effect of fCanvas::define_coord_system()
	double ahdc_x = w2x(w);
	double ahdc_y = h2y(h);	
	//printf("              ahdc_x : %lf, ahdc_y : %lf\n", ahdc_x, ahdc_y);
	// Now, I need to retrieve the closest AhdcWire arond this point (ahdc_x, ahdc_y)
	// then retrieve the layer id
	// then retrieve the waveform
	layer = -1;
	component = -1;
	AhdcWire* wire = this->getNearestAhdcWire(ahdc_x, ahdc_y, layer, component);

	if (wire != nullptr) {
		printf("======     AhdcWire  ======\n");
		printf("    x     : %lf\n", wire->x);
		printf("    y     : %lf\n", wire->y);
		printf("    layer : %d\n", layer);
		printf("    comp  : %d\n", component);
	}
	
	return wire;
}

void Window::draw_wire_signal(AhdcWire* wire, int layer, int component, std::string type) {
	if (wire != nullptr) {
		
		int tab_number = Book.get_current_page();
		if (tab_number == 0) {
			// popup window
			auto window = Gtk::make_managed<Gtk::Window>();
			std::string title = "AHDC pulse";
			if (type == "derivative") {
				title += " derivative";
			}
			window->set_title(title.c_str());
			window->set_default_size(800,600);
			char buffer[50];
			sprintf(buffer, "L%d W%d", layer, component);
			auto area = Gtk::make_managed<Gtk::DrawingArea>();
			auto draw_function = [this, wire, buffer, type] (const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
								if (wire->pulse.get_samples().size() == 0) {
									cr->set_source_rgb(0.0, 0.0, 0.0);
									cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
									cr->set_font_size(0.1*height);
									cr->move_to(0, height);
									Cairo::TextExtents te;
									cr->get_text_extents(buffer, te);
									int wpos = 0.5*width - 0.5*te.width;
									int hpos = height - 0.5*te.height;
									cr->move_to(wpos, hpos);
									cr->show_text(buffer);
								} else {
									if (type == "signal") {
										cairo_plot_waveform(cr, width, height, wire, buffer);
									}
									else if (type == "derivative") {
										cairo_plot_waveform_derivative(cr, width, height, wire, buffer);
									} 
									
								}
								};
			area->set_draw_func(draw_function);
			window->set_child(*area);
			// event controller
			std::string name = "";
			name = name + buffer + type;
			area->set_name(name);
			renderers[name.c_str()] = draw_function;
			auto secondary_mouse_click = Gtk::GestureClick::create();
			secondary_mouse_click->set_button(GDK_BUTTON_SECONDARY);
			secondary_mouse_click->signal_pressed().connect([this, secondary_mouse_click] (int, double, double) -> void {
				auto widget = secondary_mouse_click->get_widget();
				std::string name = widget->get_name();
				int width = widget->get_width();
				int height = widget->get_height();
				std::cout << "Widget name : " << name << std::endl;
				ask_user_confirmation_to_save_as_pdf(name, width, height);
			});
			area->add_controller(secondary_mouse_click);
			// show window
			window->show();
		}
	}
}

void Window::draw_wire_signal_and_derivative(AhdcWire* wire, int layer, int component) {

	auto grid = Gtk::make_managed<Gtk::Grid>();
	
	auto window0 = Gtk::make_managed<Gtk::Window>();
	window0->set_default_size(1600,1200);
	window0->set_child(*grid);
		
	// Signal
	{
		char buffer[50];
		sprintf(buffer, "L%d W%d", layer, component);
		auto area = Gtk::make_managed<Gtk::DrawingArea>();
		area->set_hexpand(true);
		area->set_vexpand(true);
		auto draw_function = [this, wire, buffer] (const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
							if (wire->pulse.get_samples().size() == 0) {
								cr->set_source_rgb(0.0, 0.0, 0.0);
								cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
								cr->set_font_size(0.1*height);
								cr->move_to(0, height);
								Cairo::TextExtents te;
								cr->get_text_extents(buffer, te);
								int wpos = 0.5*width - 0.5*te.width;
								int hpos = height - 0.5*te.height;
								cr->move_to(wpos, hpos);
								cr->show_text(buffer);
							} else {
								cairo_plot_waveform(cr, width, height, wire, buffer);
							}
						};
		area->set_draw_func(draw_function);
		grid->attach(*area, 0, 0);
		
		// event controller
		std::string name = "";
		name = name + buffer + " signal1";
		area->set_name(name);
		renderers[name.c_str()] = draw_function;

		auto secondary_mouse_click = Gtk::GestureClick::create();
		secondary_mouse_click->set_button(GDK_BUTTON_SECONDARY);
		secondary_mouse_click->signal_pressed().connect([this, secondary_mouse_click] (int, double, double) -> void {
			auto widget = secondary_mouse_click->get_widget();
			std::string name = widget->get_name();
			int width = widget->get_width();
			int height = widget->get_height();
			std::cout << "Widget name : " << name << std::endl;
			ask_user_confirmation_to_save_as_pdf(name, width, height);
		});
		area->add_controller(secondary_mouse_click);
	}

	// Derivative
	{
		char buffer[50];
		sprintf(buffer, "L%d W%d", layer, component);
		auto area = Gtk::make_managed<Gtk::DrawingArea>();
		area->set_hexpand(true);
		area->set_vexpand(true);
		auto draw_function = [this, wire, buffer] (const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
							if (wire->pulse.get_samples().size() == 0) {
								cr->set_source_rgb(0.0, 0.0, 0.0);
								cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
								cr->set_font_size(0.1*height);
								cr->move_to(0, height);
								Cairo::TextExtents te;
								cr->get_text_extents(buffer, te);
								int wpos = 0.5*width - 0.5*te.width;
								int hpos = height - 0.5*te.height;
								cr->move_to(wpos, hpos);
								cr->show_text(buffer);
							} else {
								cairo_plot_waveform_derivative(cr, width, height, wire, buffer);								
							}
						};
		area->set_draw_func(draw_function);
		grid->attach(*area, 0, 1);
		
		// event controller
		std::string name = "";
		name = name + buffer + " derivative";
		area->set_name(name);
		renderers[name.c_str()] = draw_function;

		auto secondary_mouse_click = Gtk::GestureClick::create();
		secondary_mouse_click->set_button(GDK_BUTTON_SECONDARY);
		secondary_mouse_click->signal_pressed().connect([this, secondary_mouse_click] (int, double, double) -> void {
			auto widget = secondary_mouse_click->get_widget();
			std::string name = widget->get_name();
			int width = widget->get_width();
			int height = widget->get_height();
			std::cout << "Widget name : " << name << std::endl;
			ask_user_confirmation_to_save_as_pdf(name, width, height);
		});
		area->add_controller(secondary_mouse_click);
	}

	// Signal
	{
		char buffer[50];
		sprintf(buffer, "L%d W%d", layer, component);
		auto area = Gtk::make_managed<Gtk::DrawingArea>();
		area->set_hexpand(true);
		area->set_vexpand(true);
		auto draw_function = [this, wire, buffer] (const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
							if (wire->pulse.get_samples().size() == 0) {
								cr->set_source_rgb(0.0, 0.0, 0.0);
								cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
								cr->set_font_size(0.1*height);
								cr->move_to(0, height);
								Cairo::TextExtents te;
								cr->get_text_extents(buffer, te);
								int wpos = 0.5*width - 0.5*te.width;
								int hpos = height - 0.5*te.height;
								cr->move_to(wpos, hpos);
								cr->show_text(buffer);
							} else {
								cairo_plot_waveform(cr, width, height, wire, buffer);
							}
						};
		area->set_draw_func(draw_function);
		grid->attach(*area, 1, 0);
		
		// event controller
		std::string name = "";
		name = name + buffer + " signal2";
		area->set_name(name);
		renderers[name.c_str()] = draw_function;

		auto secondary_mouse_click = Gtk::GestureClick::create();
		secondary_mouse_click->set_button(GDK_BUTTON_SECONDARY);
		secondary_mouse_click->signal_pressed().connect([this, secondary_mouse_click] (int, double, double) -> void {
			auto widget = secondary_mouse_click->get_widget();
			std::string name = widget->get_name();
			int width = widget->get_width();
			int height = widget->get_height();
			std::cout << "Widget name : " << name << std::endl;
			ask_user_confirmation_to_save_as_pdf(name, width, height);
		});
		area->add_controller(secondary_mouse_click);
	}

	// Signal incrementation
	{
		char buffer[50];
		sprintf(buffer, "L%d W%d", layer, component);
		auto area = Gtk::make_managed<Gtk::DrawingArea>();
		area->set_hexpand(true);
		area->set_vexpand(true);
		auto draw_function = [this, wire, buffer] (const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
							if (wire->pulse.get_samples().size() == 0) {
								cr->set_source_rgb(0.0, 0.0, 0.0);
								cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
								cr->set_font_size(0.1*height);
								cr->move_to(0, height);
								Cairo::TextExtents te;
								cr->get_text_extents(buffer, te);
								int wpos = 0.5*width - 0.5*te.width;
								int hpos = height - 0.5*te.height;
								cr->move_to(wpos, hpos);
								cr->show_text(buffer);
							} else {
								cairo_plot_waveform_incrementation(cr, width, height, wire, buffer);								
							}
						};
		area->set_draw_func(draw_function);
		grid->attach(*area, 1, 1);
		
		// event controller
		std::string name = "";
		name = name + buffer + " incrementation";
		area->set_name(name);
		renderers[name.c_str()] = draw_function;

		auto secondary_mouse_click = Gtk::GestureClick::create();
		secondary_mouse_click->set_button(GDK_BUTTON_SECONDARY);
		secondary_mouse_click->signal_pressed().connect([this, secondary_mouse_click] (int, double, double) -> void {
			auto widget = secondary_mouse_click->get_widget();
			std::string name = widget->get_name();
			int width = widget->get_width();
			int height = widget->get_height();
			std::cout << "Widget name : " << name << std::endl;
			ask_user_confirmation_to_save_as_pdf(name, width, height);
		});
		area->add_controller(secondary_mouse_click);
	}
	
	
	// show window
	window0->show();
	
}

void Window::on_primary_button_clicked (int n_press, double x, double y) {
	int layer, component;
	AhdcWire* wire = this->get_wire_on_mouse_clicked(n_press, x, y, layer, component);
	draw_wire_signal(wire, layer, component, "signal");
}

void Window::on_secondary_button_clicked (int n_press, double x, double y, std::string name, int width, int height) {
	int layer, component;
	AhdcWire* wire = this->get_wire_on_mouse_clicked(n_press, x, y, layer, component);
	//draw_wire_signal(wire, layer, component);

	if (wire == nullptr) {
		//ask_user_confirmation_to_save_as_pdf(name, width, height);

		//Create actions
		auto refActionGroup = Gio::SimpleActionGroup::create();
		refActionGroup->add_action("show_bank_content", [this] () {show_bank_content();});
		refActionGroup->add_action("save_as_pdf", [this, name, width, height] () {ask_user_confirmation_to_save_as_pdf(name, width, height);});
		// ... add other actions

		DrawingArea_event.insert_action_group("examplepopup", refActionGroup);

		auto m_refBuilder = Gtk::Builder::create();

		//Layout the actions in a menubar and toolbar:
		Glib::ustring ui_info =
			"<interface>"
			"  <menu id='menu-examplepopup'>"
			"    <section>"
			"		<item>"
			"        <attribute name='label' translatable='yes'>Show bank content</attribute>"
			"        <attribute name='action'>examplepopup.show_bank_content</attribute>"
			"      </item>"
			"      <item>"
			"        <attribute name='label' translatable='yes'>Save as PDF</attribute>"
			"        <attribute name='action'>examplepopup.save_as_pdf</attribute>"
			"      </item>"
			"    </section>"
			"  </menu>"
			"</interface>";

		try
		{
			m_refBuilder->add_from_string(ui_info);
		}
		catch(const Glib::Error& ex)
		{
			std::cerr << "building menus failed: " <<  ex.what();
		}

		//Get the menu:
		auto gmenu = m_refBuilder->get_object<Gio::Menu>("menu-examplepopup");
		if(!gmenu) {
			g_warning("GMenu not found");
			return;
		}
		
		if (m_MenuPopup.get_parent() == nullptr) {
			m_MenuPopup.set_parent(DrawingArea_event);
			m_MenuPopup.set_has_arrow(false);
		}
		m_MenuPopup.set_menu_model(gmenu);

		// Show menu
		const Gdk::Rectangle rect(x, y, 1, 1);
		m_MenuPopup.set_pointing_to(rect);
		m_MenuPopup.popup();

	} else {
		// Inspired by : https://gitlab.gnome.org/GNOME/gtkmm-documentation/-/blob/master/examples/book/menus/popup/examplewindow.cc?ref_type=heads
		//Create actions
		auto refActionGroup = Gio::SimpleActionGroup::create();
		refActionGroup->add_action("show_signal", [this, wire, layer, component] () {draw_wire_signal(wire, layer, component, "signal");});
		refActionGroup->add_action("show_derivative", [this, wire, layer, component] () {draw_wire_signal(wire, layer, component, "derivative");});
		refActionGroup->add_action("show_signal_and_derivative", [this, wire, layer, component] () {draw_wire_signal_and_derivative(wire, layer, component);});
		refActionGroup->add_action("debug", [this, wire, layer, component] () {show_signal_debug_information(wire, layer, component);});
		// ... add other actions

		DrawingArea_event.insert_action_group("examplepopup", refActionGroup);

		auto m_refBuilder = Gtk::Builder::create();

		//Layout the actions in a menubar and toolbar:
		Glib::ustring ui_info =
			"<interface>"
			"  <menu id='menu-examplepopup'>"
			"    <section>"
			"		<item>"
			"        <attribute name='label' translatable='yes'>Show signal</attribute>"
			"        <attribute name='action'>examplepopup.show_signal</attribute>"
			"      </item>"
			"      <item>"
			"        <attribute name='label' translatable='yes'>Show derivative</attribute>"
			"        <attribute name='action'>examplepopup.show_derivative</attribute>"
			"      </item>"
			"      <item>"
			"        <attribute name='label' translatable='yes'>Show signal and derivative</attribute>"
			"        <attribute name='action'>examplepopup.show_signal_and_derivative</attribute>"
			"      </item>"
			"      <item>"
			"        <attribute name='label' translatable='yes'>Debug signal</attribute>"
			"        <attribute name='action'>examplepopup.debug</attribute>"
			"      </item>"
			"    </section>"
			"  </menu>"
			"</interface>";

		try
		{
			m_refBuilder->add_from_string(ui_info);
		}
		catch(const Glib::Error& ex)
		{
			std::cerr << "building menus failed: " <<  ex.what();
		}

		//Get the menu:
		auto gmenu = m_refBuilder->get_object<Gio::Menu>("menu-examplepopup");
		if(!gmenu) {
			g_warning("GMenu not found");
			return;
		}
		
		if (m_MenuPopup.get_parent() == nullptr) {
			m_MenuPopup.set_parent(DrawingArea_event);
			m_MenuPopup.set_has_arrow(false);
		}
		m_MenuPopup.set_menu_model(gmenu);

		// Show menu
		const Gdk::Rectangle rect(x, y, 1, 1);
		m_MenuPopup.set_pointing_to(rect);
		m_MenuPopup.popup();
	}

	
}

AhdcWire* Window::getNearestAhdcWire(double x, double y, int & _layer, int & _component) {
	for (int s = 0; s < ahdc->GetNumberOfSectors(); s++) {
		for (int sl = 0; sl < ahdc->GetSector(s)->GetNumberOfSuperLayers(); sl++){
			for (int l = 0; l < ahdc->GetSector(s)->GetSuperLayer(sl)->GetNumberOfLayers(); l++){
				for (int w = 0; w < ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetNumberOfWires(); w++){
					AhdcWire* wire = ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetWire(w);
					double dx = wire->x - x;
					double dy = wire->y - y;
					double dr = sqrt(dx*dx + dy*dy);
					if (dr < 2) {
						_layer = 10*(sl+1) + (l+1);
						_component = w+1;
					       return wire;	
					} 
				}
			}
		}
	}
	return nullptr;
}

void Window::clearAhdcData() {
	for (int s = 0; s < ahdc->GetNumberOfSectors(); s++) {
		for (int sl = 0; sl < ahdc->GetSector(s)->GetNumberOfSuperLayers(); sl++){
			for (int l = 0; l < ahdc->GetSector(s)->GetSuperLayer(sl)->GetNumberOfLayers(); l++){
				for (int w = 0; w < ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetNumberOfWires(); w++){
					AhdcWire* wire = ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetWire(w);
					wire->pulse.reset();
					if (is_reset) wire->occ = 0;
				}
			}
		}
	}
}

void Window::updateWireStatus() {
    nWF = 0;
    minADC = 0;
    maxADC = 0;
    bool is_first = true;
	for (int s = 0; s < ahdc->GetNumberOfSectors(); s++) {
		for (int sl = 0; sl < ahdc->GetSector(s)->GetNumberOfSuperLayers(); sl++){
			for (int l = 0; l < ahdc->GetSector(s)->GetSuperLayer(sl)->GetNumberOfLayers(); l++){
				for (int w = 0; w < ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetNumberOfWires(); w++){
					AhdcWire* wire = ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetWire(w);
                    double adc            = wire->pulse.get_adcMax();
                    int nhits = wire->pulse.get_nhits();
                    bool status = update_cut_flag(wire);
                    wire->pulse.set_status(status);
                    if (nhits > 0 && status) nWF++;
                    if ((nhits > 0) && status && is_first) {
                        is_first = false;
                        minADC = adc;
                        maxADC = adc;
                    }
                    if (status) {
                        if (minADC > adc) minADC = adc;
                        if (maxADC < adc) maxADC = adc;
                    }
				}
			}
		}
	}
}

void Window::getStats(double & MIN_ADC, double & MAX_ADC, int & MIN_OCC, int & MAX_OCC) {
	AhdcWire* wire0 = ahdc->GetSector(0)->GetSuperLayer(0)->GetLayer(0)->GetWire(0);
	double adc_min = wire0->pulse.get_adcMax();
	double adc_max = adc_min;
	int occ_min = wire0->occ;
	int occ_max = occ_min;
	for (int s = 0; s < ahdc->GetNumberOfSectors(); s++) {
		for (int sl = 0; sl < ahdc->GetSector(s)->GetNumberOfSuperLayers(); sl++){
			for (int l = 0; l < ahdc->GetSector(s)->GetSuperLayer(sl)->GetNumberOfLayers(); l++){
				for (int w = 0; w < ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetNumberOfWires(); w++){
					AhdcWire* wire = ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetWire(w);
					double adc = wire->pulse.get_adcMax();
					int occ = wire->occ;
					if (adc < adc_min) adc_min = adc;
					if (adc > adc_max) adc_max = adc;
					if (occ < occ_min) occ_min = occ;
					if (occ > occ_max) occ_max = occ;
				}
			}
		}
	}
	MIN_ADC = adc_min;
	MAX_ADC = adc_max;
	MIN_OCC = occ_min;
	MAX_OCC = occ_max;
}

bool Window::is_oscillating(std::vector<double> samples) {
	int Npts = samples.size();
	if (Npts < 1){ return false; }
	// compute the derived function : df/dx
	std::vector<double> dsamples(Npts, 0.0);
	for (int i = 1; i < Npts; i++) {
		double slope = samples[i] - samples[i-1]; // devided by 1
		dsamples[i-1] = slope;
	}
	dsamples[Npts-1] = 0.0;
	// find the number of zeros
	int nzeros = 0;
	bool flag_skip_next_itr = false;
	for (int i = 2; i < Npts-1; i++) { // bin 0, 1 and Npts-1 are ignored
		if (flag_skip_next_itr) { 
			flag_skip_next_itr = false; 
			continue;
		}
		if (dsamples[i]*dsamples[i-1] < 0) {
			if (dsamples[i+1]*dsamples[i-2] < 0) { // strong condition
				nzeros++;
			}
		}
		else if (dsamples[i]*dsamples[i-1] == 0) {
			if (dsamples[i+1]*dsamples[i-2] < 0) { // strong condition
				nzeros++;
			}
			flag_skip_next_itr = true; // useful to do not count the same zero two times 
		}
		else {
			// do nothing
		}
	}
	//printf("nzeros : %d\n", nzeros);
	// output
	return (nzeros  <= 1);
}
void Window::on_zpos_value_changed() {
	const double val = this->Adjustment_zpos->get_value();
	this->zpos = val;
	for (int s = 0; s < ahdc->GetNumberOfSectors(); s++) {
		for (int sl = 0; sl < ahdc->GetSector(s)->GetNumberOfSuperLayers(); sl++){
			for (int l = 0; l < ahdc->GetSector(s)->GetSuperLayer(sl)->GetNumberOfLayers(); l++){
				for (int w = 0; w < ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetNumberOfWires(); w++){
					AhdcWire* wire = ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetWire(w);
					wire->set_z(this->zpos);
				}
			}
		}
	}
	//printf("AHDC is now view in the plane z = %lf\n", zpos);
    update_gui();
}

void Window::drawOccupancy() {
	Grid_occupancy.remove_column(2);
	Grid_occupancy.remove_column(1);
	auto area1 = Gtk::make_managed<Gtk::DrawingArea>();
	area1->set_draw_func(sigc::mem_fun(*this, &Window::on_draw_occupancy) );
	Grid_occupancy.attach(*area1, 1, 1, 1, 2);
	// ...
	auto mouse_click = Gtk::GestureClick::create();
	mouse_click->signal_pressed().connect(sigc::mem_fun(*this, &Window::on_primary_button_clicked));
	area1->add_controller(mouse_click);
	// hsitogram 2D
	auto area2 = Gtk::make_managed<Gtk::DrawingArea>();
	auto draw_function2 = [this] (const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
		hist2d_occupancy.set_xtitle("wire");
		hist2d_occupancy.set_ytitle("layer");
		this->hist2d_occupancy.draw_with_cairo(cr, width, height);
	};
	area2->set_draw_func(draw_function2);
	Grid_occupancy.attach(*area2, 2, 1, 1, 1); // left, top, width, height (width and height are used to defined the number during a fusion)
	// Contral
	auto VBox_control = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 10);
	Grid_occupancy.attach(*VBox_control, 2,2);
	auto HBox_sectors = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL);
	HBox_sectors->set_margin(10);
	HBox_sectors->set_margin_start(20);
	VBox_control->append(*HBox_sectors);
	// Clear
	auto Button_clear = Gtk::make_managed<Gtk::Button>("Clear");
	HBox_sectors->append(*Button_clear);
	Button_clear->set_hexpand();
	Button_clear->signal_clicked().connect([this] () -> void {
		this->HV_SECTOR = -1;
		drawOccupancy();
		printf("Clear HV SECTOR hightlight ...\n");
	});
	// S1
	auto Button_S1 = Gtk::make_managed<Gtk::Button>("S1");
	HBox_sectors->append(*Button_S1);
	Button_S1->set_hexpand();
	Button_S1->signal_clicked().connect([this] () -> void {
		this->HV_SECTOR = 1;
		drawOccupancy();
		printf("Hightlight HV_SECTOR %d ...\n", this->HV_SECTOR);
	});
	// S2
	auto Button_S2 = Gtk::make_managed<Gtk::Button>("S2");
	HBox_sectors->append(*Button_S2);
	Button_S2->set_hexpand();
	Button_S2->signal_clicked().connect([this] () -> void {
		this->HV_SECTOR = 2;
		drawOccupancy();
		printf("Hightlight HV_SECTOR %d ...\n", this->HV_SECTOR);
	});
	// S3
	auto Button_S3 = Gtk::make_managed<Gtk::Button>("S3");
	HBox_sectors->append(*Button_S3);
	Button_S3->set_hexpand();
	Button_S3->signal_clicked().connect([this] () -> void {
		this->HV_SECTOR = 3;
		drawOccupancy();
		printf("Hightlight HV_SECTOR %d ...\n", this->HV_SECTOR);
	});
	// S4
	auto Button_S4 = Gtk::make_managed<Gtk::Button>("S4");
	HBox_sectors->append(*Button_S4);
	Button_S4->set_hexpand();
	Button_S4->signal_clicked().connect([this] () -> void {
		this->HV_SECTOR = 4;
		drawOccupancy();
		printf("Hightlight HV_SECTOR %d ...\n", this->HV_SECTOR);
	});
	// S5
	auto Button_S5 = Gtk::make_managed<Gtk::Button>("S5");
	HBox_sectors->append(*Button_S5);
	Button_S5->set_hexpand();
	Button_S5->signal_clicked().connect([this] () -> void {
		this->HV_SECTOR = 5;
		drawOccupancy();
		printf("Hightlight HV_SECTOR %d ...\n", this->HV_SECTOR);
	});
	// S6
	auto Button_S6 = Gtk::make_managed<Gtk::Button>("S6");
	HBox_sectors->append(*Button_S6);
	Button_S6->set_hexpand();
	Button_S6->signal_clicked().connect([this] () -> void {
		this->HV_SECTOR = 6;
		drawOccupancy();
		printf("Hightlight HV_SECTOR %d ...\n", this->HV_SECTOR);
	});
	// S7
	auto Button_S7 = Gtk::make_managed<Gtk::Button>("S7");
	HBox_sectors->append(*Button_S7);
	Button_S7->set_hexpand();
	Button_S7->signal_clicked().connect([this] () -> void {
		this->HV_SECTOR = 7;
		drawOccupancy();
		printf("Hightlight HV_SECTOR %d ...\n", this->HV_SECTOR);
	});
	// S8
	auto Button_S8 = Gtk::make_managed<Gtk::Button>("S8");
	HBox_sectors->append(*Button_S8);
	Button_S8->set_hexpand();
	Button_S8->signal_clicked().connect([this] () -> void {
		this->HV_SECTOR = 8;
		drawOccupancy();
		printf("Hightlight HV_SECTOR %d ...\n", this->HV_SECTOR);
	});
	// S9
	auto Button_S9 = Gtk::make_managed<Gtk::Button>("S9");
	HBox_sectors->append(*Button_S9);
	Button_S9->set_hexpand();
	Button_S9->signal_clicked().connect([this] () -> void {
		this->HV_SECTOR = 9;
		drawOccupancy();
		printf("Hightlight HV_SECTOR %d ...\n", this->HV_SECTOR);
	});
	// TextView
	VBox_control->append(TextView_occupancy);
	TextView_occupancy.set_margin_start(20);
	TextBuffer_occupancy->set_text("\n");
	auto iter = TextBuffer_occupancy->end();
	iter = TextBuffer_occupancy->insert(iter, "-----------------------------------\n");
	iter = TextBuffer_occupancy->insert(iter, "|             Output               |\n");
	iter = TextBuffer_occupancy->insert(iter, "-----------------------------------\n");
	iter = TextBuffer_occupancy->insert(iter, "\n");
	TextView_occupancy.set_buffer(TextBuffer_occupancy);
}

void Window::on_draw_occupancy(const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
	fCanvas canvas(width, height, -80, 80, -80, 80);
	int window_size = std::min(width,height);
	canvas.set_top_margin(0.05*window_size);
	canvas.set_bottom_margin(0.05*window_size);
	canvas.set_left_margin(0.05*window_size);
	//canvas.set_right_margin(0.05*window_size);
	canvas.set_right_margin(0.15*window_size);
	canvas.set_frame_line_width(0.005);
	canvas.set_stick_width(0.002);
	canvas.set_label_size(0.5);
	canvas.set_title_size(0.6);
	canvas.set_x_start(-80);
	canvas.set_x_end(80);
	canvas.set_y_start(-80);
	canvas.set_y_end(80);
	canvas.define_coord_system(cr);
	canvas.do_not_draw_secondary_stick();
	char face_name[50];
	sprintf(face_name, "(x,y) view in plane z = %.2lf mm", zpos);
	canvas.draw_title(cr, face_name);
	canvas.draw_xtitle(cr, "");
	canvas.draw_ytitle(cr, "");
	canvas.draw_frame(cr);
	// x coord to width
	auto x2w = [canvas] (double x) {
		return canvas.x2w(x);
	};
	// y coord to height
	auto y2h = [canvas] (double y) {
		return canvas.y2h(y);
	};

	int seff = canvas.get_seff();
	int heff = canvas.get_heff();
	int weff = canvas.get_weff();
	double x_start = canvas.get_x_start();
	double x_end = canvas.get_x_end();
	double y_start = canvas.get_y_start();
	double y_end = canvas.get_y_end();
	// Draw axis orientation
	cr->set_source_rgb(0.0, 0.0, 0.0);
	cr->set_line_width(0.003*seff);
		// x axis
	cr->move_to(x2w(-70), y2h(-70));
	cr->line_to(x2w(-70+20), y2h(-70));
	cr->stroke();
	cr->move_to(x2w(-70+20), y2h(-70));
	cr->line_to(x2w(-70+20) + 20*cos(M_PI-0.25*M_PI), y2h(-70) + 10*sin(M_PI-0.25*M_PI));
	cr->line_to(x2w(-70+20) + 20*cos(M_PI+0.25*M_PI), y2h(-70) + 10*sin(M_PI+0.25*M_PI));
	cr->close_path();
	cr->fill();
	{ // x axis label
		cr->set_source_rgb(0.0, 0.0, 0.0);
		cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
		cr->set_font_size(1.2*canvas.get_label_size());
		Cairo::TextExtents te;
		cr->get_text_extents("x", te);
		cr->move_to(x2w(-70+20)+3, y2h(-70)+3);
		cr->show_text("x");
	}
		// y axis
	cr->move_to(x2w(-70), y2h(-70));
	cr->line_to(x2w(-70), y2h(-70+20));
	cr->stroke();
	cr->move_to(x2w(-70), y2h(-70+20));
	cr->line_to(x2w(-70) + 10*cos(M_PI+0.25*M_PI), y2h(-70+20) - 20*sin(M_PI+0.25*M_PI)); // minus because of the orientation :-(
	cr->line_to(x2w(-70) + 10*cos(-0.25*M_PI), y2h(-70+20) - 20*sin(-0.25*M_PI));
	cr->close_path();
	cr->fill();
	{ // y axis label
		cr->set_source_rgb(0.0, 0.0, 0.0);
		cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
		cr->set_font_size(1.2*canvas.get_label_size());
		Cairo::TextExtents te;
		cr->get_text_extents("y", te);
		cr->move_to(x2w(-70)-3-te.width, y2h(-70+20)+3);
		cr->show_text("y");
	}
		// z axis
	cr->set_source_rgb(1.0, 0.0, 0.0);
	cr->move_to(x2w(-70)+10, y2h(-70));
	cr->arc(x2w(-70),y2h(-70), 10, 0, 2*M_PI);
	cr->stroke();
	cr->move_to(x2w(-70)+3, y2h(-70));
	cr->arc(x2w(-70),y2h(-70), 3, 0, 2*M_PI);
	cr->fill();
	{ // z axis label
		cr->set_source_rgb(1.0, 0.0, 0.0);
		cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
		cr->set_font_size(1.5*canvas.get_label_size());
		Cairo::TextExtents te;
		cr->get_text_extents("z", te);
		cr->move_to(x2w(-70) + 13, y2h(-70) + 13 + te.height);
		cr->show_text("z");
	}
	
	// Draw color palette (zbar)
	double adc_min, adc_max;
	int i_occ_min, i_occ_max;
	this->getStats(adc_min, adc_max, i_occ_min, i_occ_max);
	double occ_min = (100.0*i_occ_min)/hipo_nEvent; // expressed in %
	double occ_max = (100.0*i_occ_max)/hipo_nEvent;
	//printf("adc_min : %lf, adc_max : %lf, occ_min : %lf, occ_max : %lf\n", adc_min, adc_max, occ_min, occ_max);
	fColorPalette Palette(5, 1);
	cr->set_source_rgb(0.0, 0.0, 0.0);
	cr->set_line_width(0.005*seff);
	cr->move_to(x2w(80) + 0.01*window_size, y2h(-80)); // 0.1*window_size is the extra margin of right_margin
	cr->line_to(x2w(80) + 0.1*window_size, y2h(-80));
	cr->line_to(x2w(80) + 0.1*window_size, y2h(80));
	cr->stroke();
	for (int i = 0; i < Palette.get_ncolors(); i++) {
		int ncolors = Palette.get_ncolors();
		fColor rgb = Palette.get_color(i);
		double slope = 160.0/(ncolors); // == 80 - (-80)
		double z = slope*(i-0.0) - 80.0;
		cr->set_source_rgb(rgb.r, rgb.g, rgb.b);
		cr->move_to(x2w(80) + 0.01*window_size, y2h(z));
		cr->line_to(x2w(80) +  0.1*window_size, y2h(z));
		cr->line_to(x2w(80) +  0.1*window_size, y2h(z+1.0*slope));
		cr->line_to(x2w(80) + 0.01*window_size, y2h(z+1.0*slope));
		cr->close_path();
		cr->fill();
	}
	{ // Draw occ_max
		char buffer[50];
		sprintf(buffer, "%.0lf %%", occ_max);
		fColor rgb = Palette.get_color(Palette.get_ncolors()-1);
		cr->set_source_rgb(rgb.r, rgb.g, rgb.b);
		cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
		cr->set_font_size(canvas.get_label_size());
		Cairo::TextExtents te;
		cr->get_text_extents(buffer, te);
		cr->move_to(x2w(80) + 0.05*window_size - 0.5*te.width, y2h(80) - 0.1*canvas.get_top_margin());
		cr->show_text(buffer);
	}
	// Draw occ_min
	{ 
		char buffer[50];
		sprintf(buffer, "%.0lf %%", occ_min);
		fColor rgb = Palette.get_color(0);
		cr->set_source_rgb(rgb.r, rgb.g, rgb.b);
		cr->select_font_face("@cairo:sans-serif",Cairo::ToyFontFace::Slant::NORMAL,Cairo::ToyFontFace::Weight::NORMAL);
		cr->set_font_size(canvas.get_label_size());
		Cairo::TextExtents te;
		cr->get_text_extents(buffer, te);
		cr->move_to(x2w(80) + 0.05*window_size - 0.5*te.width, y2h(-80) + 0.1*canvas.get_top_margin() + te.height);
		cr->show_text(buffer);
	}	
	// Draw AHDC geometry	
	for (int s = 0; s < ahdc->GetNumberOfSectors(); s++) {
		for (int sl = 0; sl < ahdc->GetSector(s)->GetNumberOfSuperLayers(); sl++){
			for (int l = 0; l < ahdc->GetSector(s)->GetSuperLayer(sl)->GetNumberOfLayers(); l++){
				for (int w = 0; w < ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetNumberOfWires(); w++){
					AhdcWire* wire = ahdc->GetSector(s)->GetSuperLayer(sl)->GetLayer(l)->GetWire(w);
					// max radius == 68 cm
					// the distance between to wires of the last layer (radius == 68 cm) is
					// d = | exp((n+1)*theta) - exp(n*theta) | * radius
					// theta == 360°/99; 99 is the number of wires of this layer
					// so d = radius*sqrt( (cos(theta) -1)^2 + sin(theta)^2) 
					// so d = 4.315
					// marker radius should be < d/2, we take 2.0
					double marker_size = std::min(2.0*weff/(x_end-x_start), 2.0*heff/(y_end-y_start));
					cr->set_line_width(0.002*seff);
					cr->set_source_rgba(0.0, 0.0, 0.0,0.5);
					// if the previous reference point of the cairo context is not in the curve (when using cr->arc(...))
					// a straight line is added from the previous point to the place where the arc is started
					// solution : move_to the start place before setting the path
					//printf("%lf %lf %lf\n", wire->x, wire->y, wire->z);
					cr->move_to(x2w(wire->x) + marker_size, y2h(wire->y)); // correspond to angle == 0 
					cr->arc(x2w(wire->x), y2h(wire->y) , marker_size, 0, 2*M_PI);
					cr->stroke();
					//if ((wire->x == 0) && (wire->y < 0)) {
					if (w == 0) {
						// these wires have a component id == 1 (it is the start of the numerotation)
						cr->set_line_width(0.002*seff);
						cr->set_source_rgba(1.0, 0.0, 0.0, 1.0);
						cr->move_to(x2w(wire->x) + marker_size, y2h(wire->y));
						cr->arc(x2w(wire->x), y2h(wire->y) , marker_size, 0, 2*M_PI);
						cr->stroke();
					}
					// show activated wires
					double occ = wire->occ;
					if (occ > 0) {
						if (occ_min != occ_max) {
							int ncolors = Palette.get_ncolors();
                            //printf("(occ : %d, hipo_nEvent : %ld) ", wire->occ, hipo_nEvent);
							double occ_percent = (100.0*occ)/hipo_nEvent; 
							double slope = (1.0*(ncolors-1))/(occ_max - 0.0);
							int color = floor(slope*(occ_percent-0.0) + 0.0);
							//printf("occ_min : %.0lf, occ_max : %.0lf\n", occ_min, occ_max);
							//printf("color : %d\n", color);
							fColor rgb = Palette.get_color(color);
							cr->set_source_rgb(rgb.r, rgb.g, rgb.b);
						} else {
							fColor rgb = Palette.get_color(0);
							cr->set_source_rgb(rgb.r, rgb.g, rgb.b);
						}
						double marker_size = std::min(2.0*weff/(x_end-x_start), 2.0*heff/(y_end-y_start));
						cr->arc(x2w(wire->x), y2h(wire->y) , marker_size, 0, 2*M_PI);
						cr->fill();
					}
					// highlight HV_SECTOR
					int layer = 10*(sl+1) + (l+1);
					int component = w+1;
					int crate, slot, channel, hv, sub_hv;
					Get_HV_sector(1, layer, component, crate, slot, channel, hv, sub_hv);
					if (HV_SECTOR == hv) {
						if 	(sub_hv == 1) {
							cr->set_source_rgba(127/255.0, 0/255.0, 255/255.0, 1.0);
						}
						else if (sub_hv == 2) {
							cr->set_source_rgba(1.0, 0.0, 0.945, 1.0);
						}
						else if (sub_hv == 3) {
							cr->set_source_rgba( 1.0, 0.0, 0.0, 1.0);
						}
						cr->arc(x2w(wire->x), y2h(wire->y) , marker_size, 0, 2*M_PI);
						cr->fill();
					}
				
				}
			}
		}
	}
	// TEST
	/*TCanvas* canvas1 = new TCanvas("all","all hist 2d",1800, 990);
	hist2d_occupancy.get_root_histo()->Draw("COLZ");
	canvas1->Print("../output/test_fh2d.pdf");
	delete canvas1;	*/
}

void Window::on_draw_3Dview(const Cairo::RefPtr<Cairo::Context>& cr, int width, int height) {
	//printf("w : %d, h : %d\n", width, height);
	//cr->translate(0, height);
	//cr->scale(1.0, -1.0);
	//cr->move_to(50,50);
	//cr->set_source_rgb(0.0, 0.0, 0.0);
	//cr->set_line_width(10);
	//cr->rectangle(80,20, 100, 100);
	//cr->stroke();
	Frame::test1(angle_alpha, angle_beta, angle_gamma, cr, width, height);	
}

int Window::layer2number(int digit) {
	if      (digit == 11) {
		return 1;
	} 
	else if (digit == 21) {
		return 2;
	} 
	else if (digit == 22) {
		return 3;
	} 
	else if (digit == 31) {
		return 4;
	} 
	else if (digit == 32) {
		return 5;
	} 
	else if (digit == 41) {
		return 6;
	} 
	else if (digit == 42) {
		return 7;
	} 
	else if (digit == 51) {
		return 8;
	} else {
		return -1; // not a layer
	}
}

/**
 * @brief Convert wire number (number from 0 to 575) to (sector,layer,component) ids
 * 
 * This is the invert operation of  @link slc2wire(int, int, int) @endlink 
 * 
 * @param wire wire number between 0 and  576 (excluded)
 * @param sector sector (always 1 for the AHDC)
 * @param layer is actually (superlayerId*10 + layerId)
 * @param component component id
 */
void Window::wire2slc(int wire, int & sector, int & layer, int & component) {
        sector = 1;
        if (wire < 47) {
            layer = 11;
            component = wire + 1;
        }
        else if ((47 <= wire) && (wire < 47 + 56)) {
            layer = 21;
            component = wire - 47 + 1;
        }
        else if ((47 + 56 <= wire) && (wire < 47 + 56 + 56)) {
            layer = 22;
            component = wire - 47 - 56 + 1;
        }
        else if ((47 + 56 + 56 <= wire) && (wire < 47 + 56 + 56 + 72)) {
            layer = 31;
            component = wire - 47 - 56 - 56 + 1;
        }
        else if ((47 + 56 + 56 + 72 <= wire) && (wire < 47 + 56 + 56 + 72 + 72)) {
            layer = 32;
            component = wire - 47 - 56 - 56 - 72 + 1;
        }
        else if ((47 + 56 + 56 + 72 + 72 <= wire) && (wire < 47 + 56 + 56 + 72 + 72 + 87)) {
            layer = 41;
            component = wire - 47 - 56 - 56 - 72 - 72 + 1;
        }
        else if ((47 + 56 + 56 + 72 + 72 + 87 <= wire) && (wire < 47 + 56 + 56 + 72 + 72 + 87 + 87)) {
            layer = 42;
            component = wire - 47 - 56 - 56 - 72 - 72 - 87 + 1;
        }
        else { // ((47 + 56 + 56 + 72 + 72 + 87 + 87 <= wire) && (wire < 47 + 56 + 56 + 72 + 72 + 87 + 87 + 99)) {
            layer = 51;
            component = wire - 47 - 56 - 56 - 72 - 72 - 87 - 87 + 1;
        }
}

void Window::Get_HV_sector(int sector, int layer, int component, int & crate, int & slot, int & channel, int & hv, int & sub_hv) {
	AhdcMapping::GetDreamChannel(1, layer, component, crate, slot, channel);
	hv = -1;
	sub_hv = -11;
	// read hv_notes.txt
	if (slot == 1) { 
		hv = (channel-1)/64 + 1;
		if (hv % 2 == 0) hv--;
		else hv++;
		int num = (channel-1)%64 + 1;
		if ((num >= 1) && (num <= 23)) {
			sub_hv = 3;
		}
		else if ((num >= 24) && (num <= 45)) {
			sub_hv = 2;
		}
		else if ((num >= 46) && (num <= 64)) {
			sub_hv = 1;
		}
	}
	else if (slot == 4) { // hv only 9
		// read hv_notes.txt
		hv = (channel-1)/64 + 1;
		if (hv == 2) { hv = 9;}
		if (hv != 9) {
			if (hv % 2 == 0) hv--;
			else hv++;
		}
		int num = (channel-1)%64 + 1;
		if ((num >= 1) && (num <= 23)) {
			sub_hv = 3;
		}
		else if ((num >= 24) && (num <= 45)) {
			sub_hv = 2;
		}
		else if ((num >= 46) && (num <= 64)) {
			sub_hv = 1;
		}
	}
}

// bool Window::update_cut_flag(double adcMax, double adcOffset, double baselineConstant, double baselineSlope, double leadingEdgeTime, double calibratedTime, double timeOverThreshold, double timeMax, int wfType) {
bool Window::update_cut_flag(AhdcWire* wire) {
    bool flag = false; 
	AhdcPulse& p = wire->pulse;
	int wfType = p.get_wfType();
    // flag = true means that the wire should be shown
    // wfType cuts : have priority
    if (flag_apply_wfType_cuts) {
        std::vector<int> authorisedValues;
        std::vector<bool> all_flags = {flag_wfType_0, flag_wfType_1, flag_wfType_2, flag_wfType_3, flag_wfType_4, flag_wfType_5, flag_wfType_6};
        for (int i = 0; i <= 6; i++) {
            if (all_flags[i]) authorisedValues.push_back(i); 
        }
        if (authorisedValues.empty()) { flag = false; } // no flag cuts to be applied
        else {
            bool is_good_wfType = false;
            for (int i : authorisedValues) {
                is_good_wfType = (wfType == i);
                if (is_good_wfType) break;
            }
            flag = is_good_wfType;
        }
    }
    // raw cuts
    if (flag_apply_raw_cuts) {
		double adcMax = p.get_adcMax();
		double adcOffset = p.get_adcOffset();
		double baselineConstant = p.get_baselineConstant();
		double baselineSlope = p.get_baselineSlope();
		double leadingEdgeTime = p.get_leadingEdgeTime();
		double calibratedTime = p.get_calibratedTime();
		double timeOverThreshold = p.get_timeOverThreshold();
		double timeMax = p.get_timeMax();
        if ((adcMax < 0) || (adcOffset < 0) || (leadingEdgeTime < 0) || (timeOverThreshold < 0) || (timeMax < 0)) {return false;}
        flag = flag && 
                (adcMax >= cut_amplitude_min) && 
                (adcMax <= cut_amplitude_max) && 
                (adcOffset >= cut_adcOffset_min) && 
                (adcOffset <= cut_adcOffset_max) && 
				(baselineConstant >= cut_baselineConstant_min) && 
                (baselineConstant <= cut_baselineConstant_max) && 
				(baselineSlope >= cut_baselineSlope_min) && 
                (baselineSlope <= cut_baselineSlope_max) && 
                (leadingEdgeTime >= cut_leadingEdgeTime_min) &&
                (leadingEdgeTime <= cut_leadingEdgeTime_max) &&
				(calibratedTime >= cut_calibratedTime_min) &&
                (calibratedTime <= cut_calibratedTime_max) &&
                (timeOverThreshold >= cut_timeOverThreshold_min) && 
                (timeOverThreshold <= cut_timeOverThreshold_max) &&
                (timeMax >= cut_timeMax_min) &&
                (timeMax <= cut_timeMax_max);
        //printf("flag : %s\n", flag ? "True" : "False");
    }
    if (!flag_apply_wfType_cuts && !flag_apply_raw_cuts) {
        flag = true;
    }
    return flag;
}

void Window::update_gui() {
    updateWireStatus();

	char text[50];
	sprintf(text, "%ld", hipo_nEvent);
	Entry_event_number.set_text(text);
	Label_info.set_text(TString::Format("/%lu, Progress : %.2lf %%, Number of WF : %d ..., ntracks : %d", hipo_nEventMax, 100.0*hipo_nEvent/hipo_nEventMax, nWF, ntracks).Data());

    int tab_number = Book.get_current_page();
    if      (tab_number == 0) {
        DrawingArea_event.queue_draw();
        drawWaveforms();
    }
    else if (tab_number == 1) {
        drawWaveformsPerLayer();
    }
    else if (tab_number == 2) {
        drawHistograms();
    }
    else if (tab_number == 3) {
        drawOccupancy();
    }
    else {
        // do nothing
    }
}

void Window::restart_histograms() {
	hist1d_adcMax.reset();
	hist1d_leadingEdgeTime.reset();
	hist1d_timeOverThreshold.reset();
	hist1d_timeMax.reset();
	hist1d_adcOffset.reset();
    hist1d_calibratedTime.reset();
	hist2d_occupancy.reset();
}

void Window::ask_user_confirmation_to_save_as_pdf(std::string name, int width, int height) {
	//auto dialog = Gtk::make_managed<Gtk::AlertDialog>();
	auto dialog = Gtk::AlertDialog::create();
	dialog->set_message("Do you want to save it as PDF?");
	//dialog->set_detail("");
	dialog->set_buttons({"YES", "NO"}); 
	dialog->set_default_button(1); // 0 --> YES; 1 --> NO
	//dialog->choose(*this, sigc::mem_fun(*this, &Window::on_question_dialog_finish));
	dialog->choose(*this, [this, dialog, name, width, height] (const Glib::RefPtr<Gio::AsyncResult>& result) -> void {
		try {
			const int response_id = dialog->choose_finish(result);
			switch (response_id) {
				case 0:
					std::cout << "You ask to save this widget as PDF." << std::endl;
					this->select_file_to_save_as_pdf(name, width, height);
					break;
				case 1:
					std::cout << "You refuse to save this widget as PDF." << std::endl;
					break;
				default:
					std::cout << "You refuse to save this widget as PDF." << std::endl;
					break;
			}
		} 
		catch (const Gtk::DialogError& err)	{
		// Can be thrown by m_pDialog->choose_finish(result).
			std::cout << "DialogError, " << err.what() << std::endl;
		}
		catch (const Glib::Error& err)
		{
			std::cout << "Unexpected exception. " << err.what() << std::endl;
		}
	});
}

void Window::select_file_to_save_as_pdf(std::string name, int width, int height) {
	// creata dialg
	auto dialog = Gtk::FileDialog::create();
	
	// define filters
	auto filters = Gio::ListStore<Gtk::FileFilter>::create();

	auto filter_pdf = Gtk::FileFilter::create();
	filter_pdf->set_name("PDF files");
	filter_pdf->add_pattern("*.pdf");
	filters->append(filter_pdf);

	auto filter_any = Gtk::FileFilter::create();
	filter_any->set_name("Any files");
	filter_any->add_pattern("*");
	filters->append(filter_any);

	dialog->set_filters(filters);

	dialog->save(*this,[this, dialog, name, width, height] (const Glib::RefPtr<Gio::AsyncResult>& result) -> void {
		try
		{
			auto file = dialog->save_finish(result);

			// Notice that this is a std::string, not a Glib::ustring.
			pdf_output_name = file->get_path();
			// add suffix if necessary
			if (!Glib::str_has_suffix(pdf_output_name, ".pdf")) pdf_output_name += ".pdf";

			// exorte as pdf
			this->export_as_pdf(name, width, height);

			std::cout << "PDF file created : " <<  pdf_output_name << std::endl;
		}
		catch (const Gtk::DialogError& err)
		{
			// Can be thrown by dialog->open_finish(result).
			std::cout << "No file selected. " << err.what() << std::endl;
		}
		catch (const Glib::Error& err)
		{
			std::cout << "Unexpected exception. " << err.what() << std::endl;
		}
	});

}

void Window::export_as_pdf(std::string name, int width, int height) {
	auto functor = renderers[name];
	auto surface = Cairo::PdfSurface::create(pdf_output_name, width, height);
	auto cr = Cairo::Context::create(surface);
	functor(cr, width, height);
	cr->show_page();
}

std::vector<double> Window::linear_regression(const std::vector<double> & x, const std::vector<double> & y) {
    if (x.size() != y.size()) return {0,0};
    int N = x.size();

    double sum_x = 0;
    double sum_y = 0;
    double sum_x2 = 0;
    double sum_y2 = 0;
    double sum_xy = 0;

    for (int i = 0; i < N; i++) {
        sum_x += x[i];
        sum_y += y[i];
        sum_x2 += x[i]*x[i];
        sum_y2 += y[i]*y[i];
        sum_xy += x[i]*y[i];
    }

    std::vector<double> b(2);
    double denum = N*sum_x2 - sum_x*sum_x;
    b[0] = (sum_y*sum_x2 - sum_x*sum_xy)/denum;
    b[1] = (N*sum_xy - sum_x*sum_y)/denum;

    return b;
}


void Window::on_entry_event_number_activate() {
	if (filename == "") return;
	std::string entry = Entry_event_number.get_text();
	int integer = std::atoi(entry.c_str());
	dataEventAction(integer);
}

bool Window::hasAHitOnAllLayers(int trackid, hipo::bank hitBank) {
    using USet = std::unordered_set<long long>;
    USet listOfLayers;
	//std::cout << "Layer triggered : ";
    for (int i = 0; i < hitBank.getRows(); i ++) {
        if (hitBank.getInt("trackid", i) == trackid) {
            int layer = 10*hitBank.getByte("superlayer", i) + hitBank.getByte("layer", i);
            listOfLayers.insert(layer);
			//std::cout << layer << " ";
        }
    }
	std::cout << std::endl;
    USet allLayers = {11, 21, 22, 31, 32, 41, 42, 51};
    USet r;
	//std::cout << "r : ";
    for (auto x : allLayers) {
        if (listOfLayers.count(x)) {
            r.insert(x);
			//std::cout << x << " ";
        }
    }
	//std::cout << " (size : "<< r.size() << ")" << std::endl;
    return r.size() == 8;
}

bool Window::hasAHitOnAllSuperlayers(int trackid, hipo::bank hitBank) {
    using USet = std::unordered_set<long long>;
    USet listOfSLayers;
	//std::cout << "Super Layer triggered : ";
    for (int i = 0; i < hitBank.getRows(); i ++) {
        if (hitBank.getInt("trackid", i) == trackid) {
            int slayer = hitBank.getByte("superlayer", i);
            listOfSLayers.insert(slayer);
			//std::cout << slayer << " ";
        }
    }
	//std::cout << std::endl;
    USet allLayers = {1, 2, 3, 4, 5};
    USet r;
	//std::cout << "r : ";
    for (auto x : allLayers) {
        if (listOfSLayers.count(x)) {
            r.insert(x);
			//std::cout << x << " ";
        }
    }
	//std::cout << " (size : "<< r.size() << ")" << std::endl;
    return r.size() == 5;
}

#include "hipo4/dictionary.h"
void Window::printHipoBankValue(std::ostringstream & out, hipo::bank & bank, hipo::schema & bankSchema, int schemaEntry, int row) {
	/// inspired by hipo::bank::printValue(...)

	using namespace hipo;
	switch(bankSchema.getEntryType(schemaEntry)) {
		case kByte:
		case kShort:
		case kInt:
			//printf("%8d ", bank.getInt(schemaEntry, row));
			out << std::setw(8) << bank.getInt(schemaEntry, row) << " ";
			break;
		case kFloat:
			//printf("%8.5f ", bank.getFloat(schemaEntry, row));
			out << std::setw(8) << std::setprecision(5) << bank.getFloat(schemaEntry, row) << " ";
			break;
		case kDouble:
			//printf("%8.5f ", bank.getDouble(schemaEntry, row));
			out << std::setw(8) << std::setprecision(5) << bank.getDouble(schemaEntry, row) << " ";
			break;
		case kLong:
			//printf("%14ld ", bank.getLong(schemaEntry, row));
			out << std::setw(14) << bank.getInt(schemaEntry, row) << " ";
			break;
	}
}

std::string Window::printHipoBankIntoString(hipo::bank & bank) {
	/// inspired by hipo::bank::show()
	std::ostringstream out;
	hipo::schema & bankSchema = bank.getSchema();
	for(int i = 0; i < bankSchema.getEntries(); i++){
		//printf("%18s : ", bankSchema.getEntryName(i).c_str());
		out << std::setw(18) << bankSchema.getEntryName(i) << " : ";
		for(auto const& k : bank.getRowList()) {
			//bank.printValue(i, k);
			printHipoBankValue(out, bank, bankSchema, i, k);
		}
		out << "\n";
			
		//printf("\n");
	}
	return out.str();
}

void Window::show_bank_content() {
	auto window = Gtk::make_managed<Gtk::Window>();
	window->set_size_request(800,500);
	window->set_expand();
	char title[50];
	sprintf(title, "Terminal / evt %ld", hipo_nEvent);
	window->set_title(title);
	
	auto m_TextView = Gtk::make_managed<Gtk::TextView>();
	m_TextView->set_wrap_mode(Gtk::WrapMode::WORD);
	m_TextView->set_monospace(true);          // police monospace
    m_TextView->set_editable(false);          // optionnel : lecture seule
    m_TextView->set_cursor_visible(false);    // optionnel
    m_TextView->add_css_class("terminal");    // pour le style ci-dessous
	window->set_child(*m_TextView);

	// Couleurs du terminal Ubuntu
    auto css = Gtk::CssProvider::create();
    css->load_from_data(
        "textview.terminal, textview.terminal text {"
        "  background-color: #300A24;"   // aubergine Ubuntu
        "  color: #FFFFFF;"
        "}");
    Gtk::StyleContext::add_provider_for_display(
        Gdk::Display::get_default(), css,
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

	auto m_refTextBuffer = Gtk::TextBuffer::create();
	
	// bank contents
	std::string track_bank_str = printHipoBankIntoString(trackBank);
	std::string hit_bank_str = printHipoBankIntoString(hitBank);
	std::string out = "### AHDC::kftrack\n";
	out += track_bank_str;
	out += "\n\n";
	out += "### AHDC::hits\n";
	out += hit_bank_str;
	out += "\n\n";
	
	
	m_refTextBuffer->set_text(out.c_str());
	m_TextView->set_buffer(m_refTextBuffer);
	window->show();
}


/** Main function */
int main (int argc, char * argv[]) {
	std::cout << "Start GUi..." << std::endl;
    
    std::time_t t = std::time(nullptr);
    long long t_int = static_cast<long long>(t);
    std::string name = std::string("org.gtkmm.example.amon.time") + std::to_string(t_int);

	auto app = Gtk::Application::create(name.c_str());
	//auto app = Gtk::Application::create("org.gtkmm.example.amon");

	return app->make_window_and_run<Window>(argc, argv);
}



