/****************************************************
 * AhdcPulse.cpp
 *
 * @author Felix Touchte Codjo
 * @date March 25, 2025
 * *************************************************/

#include "AhdcPulse.h"

AhdcPulse::AhdcPulse() {
	integral = 0;
	adcMax = -1;
	adcOffset = 0;
	timeMax = 0;
	leadingEdgeTime = 0;
	timeOverThreshold = 0;
	constantFractionTime = 0;
	calibratedTime = 0;
    wfType = 100; // non defined
    status = false;
    nhits = 0;
}

void AhdcPulse::reset() {
	samples.clear();	
	integral = 0;
	adcMax = 0;
	adcOffset = 0;
	timeMax = 0;
	leadingEdgeTime = 0;
	timeOverThreshold = 0;
	constantFractionTime = 0;
	calibratedTime = 0;
    wfType = -1; // non defined
    status = false;
    nhits = 0;
	belongToATrack = false;
}

void AhdcPulse::set_integral(double _integral) { integral = _integral;}
void AhdcPulse::set_adcMax(double _adcMax) { adcMax = _adcMax;}
void AhdcPulse::set_adcOffset(double _adcOffset) { adcOffset = _adcOffset;}
void AhdcPulse::set_baselineConstant(double _baselineConstant) { baselineConstant = _baselineConstant;}
void AhdcPulse::set_baselineSlope(double _baselineSlope) { baselineSlope = _baselineSlope;}
void AhdcPulse::set_timeMax(double _timeMax) { timeMax = _timeMax;}
void AhdcPulse::set_leadingEdgeTime(double _leadingEdgeTime) { leadingEdgeTime = _leadingEdgeTime;}
void AhdcPulse::set_calibratedTime(double _calibratedTime) { calibratedTime = _calibratedTime;}
void AhdcPulse::set_timeOverThreshold(double _timeOverThreshold) { timeOverThreshold = _timeOverThreshold;}
void AhdcPulse::set_constantFractionTime(double _constantFractionTime) { constantFractionTime = _constantFractionTime;}
void AhdcPulse::set_binOffsetInf(int _binOffsetInf) { binOffsetInf = _binOffsetInf;}
void AhdcPulse::set_samples(std::vector<double> _samples) { samples = _samples;}
void AhdcPulse::set_wfType(int _type) { wfType = _type;}
void AhdcPulse::set_status(bool _status) { status = _status;}
void AhdcPulse::triggered() { nhits++;}
void AhdcPulse::set_belong_to_a_track(bool _bool) { belongToATrack = _bool;}
void AhdcPulse::set_str(std::string _str) {str= _str;}
void AhdcPulse::set_binOffsetSup(int _binOffsetSup) { binOffsetSup = _binOffsetSup;}

double AhdcPulse::get_integral() const {return integral;}
double AhdcPulse::get_adcMax() const {return adcMax;}
double AhdcPulse::get_adcOffset() const {return adcOffset;}
double AhdcPulse::get_baselineConstant() const {return baselineConstant;}
double AhdcPulse::get_baselineSlope() const {return baselineSlope;}
double AhdcPulse::get_timeMax() const {return timeMax;}
double AhdcPulse::get_leadingEdgeTime() const {return leadingEdgeTime;}
double AhdcPulse::get_calibratedTime() const {return calibratedTime;}
double AhdcPulse::get_timeOverThreshold() const {return timeOverThreshold;}
double AhdcPulse::get_constantFractionTime() const {return constantFractionTime;}
int    AhdcPulse::get_binOffsetInf() const {return binOffsetInf;}
std::vector<double> AhdcPulse::get_samples() const {return samples;}
int AhdcPulse::get_wfType() const { return wfType;}
bool AhdcPulse::get_status() const { return status;}
bool AhdcPulse::is_masked() const { return !status || nhits == 0;}
int AhdcPulse::get_nhits() const { return nhits;}
bool AhdcPulse::belong_to_a_track() const { return belongToATrack;}
std::string AhdcPulse::get_str() const {return str;}
int AhdcPulse::get_binOffsetSup() const {return binOffsetSup;}
