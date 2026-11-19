#pragma once
#include "Constants.hh"
#include "G4Threading.hh"   // G4ThreadLocal
#include "G4LorentzVector.hh"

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
  double px_lab_plus = 0.0;
  double py_lab_plus = 0.0;
  double pz_lab_plus = 0.0;
  double px_lab_minus = 0.0;
  double py_lab_minus = 0.0;
  double pz_lab_minus = 0.0;
  int    nOutgoing  = 0;
  int    hits[SimConfig::DET_NARMS * SimConfig::DET_NPLANES] = {0};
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
inline void RecordLabPlus(G4LorentzVector p_lab_plus) {
  gEvt.px_lab_plus = p_lab_plus.x()/MeV;
  gEvt.py_lab_plus = p_lab_plus.y()/MeV;
  gEvt.pz_lab_plus = p_lab_plus.z()/MeV;
  gEvt.theta_lab_plus = std::atan2(std::sqrt(gEvt.px_lab_plus*gEvt.px_lab_plus + gEvt.py_lab_plus*gEvt.py_lab_plus), gEvt.pz_lab_plus);
  gEvt.phi_lab_plus = std::atan2(gEvt.py_lab_plus, gEvt.px_lab_plus);
  gEvt.p_lab_plus = p_lab_plus.rho()/MeV;
}
inline void RecordLabMinus(G4LorentzVector p_lab_minus) {
  gEvt.px_lab_minus = p_lab_minus.x()/MeV;
  gEvt.py_lab_minus = p_lab_minus.y()/MeV;
  gEvt.pz_lab_minus = p_lab_minus.z()/MeV;
  gEvt.theta_lab_minus = std::atan2(std::sqrt(gEvt.px_lab_minus*gEvt.px_lab_minus + gEvt.py_lab_minus*gEvt.py_lab_minus), gEvt.pz_lab_minus);
  gEvt.phi_lab_minus = std::atan2(gEvt.py_lab_minus, gEvt.px_lab_minus);
  gEvt.p_lab_minus = p_lab_minus.rho()/MeV;
}
inline void IncOutgoing() { ++gEvt.nOutgoing; }
inline void IncHit(int arm, int plane) {
  const int idx = arm * SimConfig::DET_NPLANES + plane;
  if (idx >= 0 && idx < (int)(SimConfig::DET_NARMS * SimConfig::DET_NPLANES)) gEvt.hits[idx] += 1;
}

} // namespace UserData
