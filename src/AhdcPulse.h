/****************************************************
 * AhdcPulse.h
 *
 * @author Felix Touchte Codjo
 * @date March 25, 2025
 * *************************************************/

#ifndef AHDC_PULSE
#define AHDC_PULSE

#include <vector>
#include <string>

class AhdcPulse {
	std::vector<double> samples;
	std::string str;
	int wfType;
	double integral;
	double adcMax;
	double adcOffset;
	double baselineConstant;
	double baselineSlope;
	double timeMax;
	double leadingEdgeTime;
	double calibratedTime;
	double timeOverThreshold;
	double constantFractionTime;
	int binOffsetInf; ///< prior this bin, all values are zero: they are artifacts (good bin >= Inf and < Sup)
	int binOffsetSup; ///< starting this bin, all values are zero: they are artifacts
    bool status;
    int nhits; // it may happen that we have several hits on this wires, in that case we should have vectors of waveforms, wfType, integral, ... TO BE DONE later
	bool belongToATrack;
public :
	AhdcPulse();
	void reset();
	void set_integral(double _integral);
	void set_adcMax(double _adcMax);
	void set_adcOffset(double _adcOffset);
	void set_baselineConstant(double _baselineConstant);
	void set_baselineSlope(double _baselineSlope);
	void set_timeMax(double _timeMax);
	void set_leadingEdgeTime(double _leadingEdgeTime);
	void set_calibratedTime(double _calibratedTime);
	void set_timeOverThreshold(double _timeOverThreshold);
	void set_constantFractionTime(double _constantFractionTime);
	void set_binOffsetInf(int _binOffsetInf);
	void set_samples(std::vector<double> _samples);
	void set_wfType(int _type);
    void set_status(bool _status);
    void triggered();
	void set_belong_to_a_track(bool boolean);
	void set_str(std::string _str);
	void set_binOffsetSup(int _binOffsetSup);

	double get_integral() const;
	double get_adcMax() const;
	double get_adcOffset() const;
	double get_baselineConstant() const;
	double get_baselineSlope() const;
	double get_timeMax() const;
	double get_leadingEdgeTime() const;
	double get_calibratedTime() const;
	double get_timeOverThreshold() const;
	double get_constantFractionTime() const;
	int get_binOffsetInf() const;
	std::vector<double> get_samples() const;
    int get_wfType() const;
    bool get_status() const;
    bool is_masked() const;
    int get_nhits() const;
	bool belong_to_a_track() const;
	std::string get_str() const;
	int get_binOffsetSup() const;
};

#endif
