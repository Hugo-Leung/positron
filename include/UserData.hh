#pragma once
#include "Constants.hh"
#include "G4Threading.hh"   // G4ThreadLocal

namespace UserData {

struct EventCounters {
  int    eventID    = -1;
  double beamE_MeV  = 0.0;
  double beamX_mm   = 0.0;
  double beamY_mm   = 0.0;
  double beamZ_mm   = 0.0;
  double theta_cm = 0.0;
  double phi_cm   = 0.0;
  double p_cm     = 0.0;
  double theta_lab_plus = 0.0;
  double phi_lab_plus   = 0.0;
  double p_lab_plus     = 0.0;
  double theta_lab_minus = 0.0;
  double phi_lab_minus   = 0.0;
  double p_lab_minus     = 0.0;
  int    nOutgoing  = 0;
  int    hits[SimConfig::NUM_ARMS * SimConfig::DET_NPLANES] = {0};
};

extern G4ThreadLocal EventCounters gEvt;

inline void ResetEvent(int id) {
  gEvt.eventID   = id;
  gEvt.nOutgoing = 0;
  
  for (int& h : gEvt.hits) h = 0;
}
inline void RecordBeam(double E_MeV, double x_mm, double y_mm, double z_mm) {
  gEvt.beamE_MeV = E_MeV;
  gEvt.beamX_mm  = x_mm;
  gEvt.beamY_mm  = y_mm;
  gEvt.beamZ_mm  = z_mm;
}
inline void RecordCM(double theta_cm, double phi_cm, double p_cm) {
  gEvt.theta_cm = theta_cm;
  gEvt.phi_cm   = phi_cm;
  gEvt.p_cm     = p_cm;
}
inline void RecordLabPlus(double theta_lab, double phi_lab, double p_lab) {
  gEvt.theta_lab_plus = theta_lab;
  gEvt.phi_lab_plus   = phi_lab;
  gEvt.p_lab_plus     = p_lab;
}
inline void RecordLabMinus(double theta_lab, double phi_lab, double p_lab) {
  gEvt.theta_lab_minus = theta_lab;
  gEvt.phi_lab_minus   = phi_lab;
  gEvt.p_lab_minus     = p_lab;
}
inline void IncOutgoing() { ++gEvt.nOutgoing; }
inline void IncHit(int arm, int plane) {
  const int idx = arm * SimConfig::DET_NPLANES + plane;
  if (idx >= 0 && idx < (int)(SimConfig::NUM_ARMS * SimConfig::DET_NPLANES)) gEvt.hits[idx] += 1;
}

} // namespace UserData
