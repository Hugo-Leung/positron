#pragma once
#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"
#include "globals.hh"
#include <array>

namespace SimConfig {

  // ===== World =====
  static constexpr G4double WORLD_SIZE_X = 10.0*m;
  static constexpr G4double WORLD_SIZE_Y = 10.0*m;
  static constexpr G4double WORLD_SIZE_Z = 10.0*m;

  // ===== Target (Iron) =====
  static constexpr G4double TARGET_THICKNESS = 0.5*mm;
  static constexpr G4double TARGET_SIZE_X    = 0.10*m;
  static constexpr G4double TARGET_SIZE_Y    = 0.10*m;
  static constexpr G4double TARGET_Z_CENTER  = 0.0*mm;

  // ===== Beam =====
  static constexpr G4double BEAM_ENERGY    = 110.0*MeV;
  static constexpr G4double BEAM_RADIUS    = 2.0*mm;
  static constexpr G4double BEAM_Z_START   = -1.0*mm;
  static constexpr G4int    BEAM_PARTICLES_PER_EVENT = 1;


  // ===== Interaction vertex =======
  static constexpr G4double VTX_PHI_MIN = -M_PI;
  static constexpr G4double VTX_PHI_MAX = M_PI;
  static constexpr G4double VTX_THETA_MIN = 45*deg;
  static constexpr G4double VTX_THETA_MAX = 135*deg;

  // ===== Magnet (Uniform Dipole Field in y) =====
  static constexpr G4double MAGNET_Z_START   = 0.5*m;
  static constexpr G4double MAGNET_Z_END     = 1.*m;
  static constexpr G4double MAGNET_LENGTH    = MAGNET_Z_END - MAGNET_Z_START; // 1 m
  static constexpr G4double MAGNET_APERTURE_X= 1.0*m;
  static constexpr G4double MAGNET_APERTURE_Y= 1.0*m;
  static constexpr G4double MAGNET_BDL       = 0.025*tesla*m;
  static constexpr G4double MAGNET_BY        = MAGNET_BDL / MAGNET_LENGTH;    // 0.03 T
  static constexpr G4double MAGNET_Z_CENTER  = 0.5*(MAGNET_Z_START + MAGNET_Z_END);

  
  // ===== Collimator (Tungsten) =====
  static constexpr G4double COLLIMATOR_THICKNESS = 10.0*mm;                           // 1 cm
  static constexpr G4double COLLIMATOR_Z_CENTER  = 0.5*(TARGET_Z_CENTER + MAGNET_Z_START); // 0.5 m
  static constexpr G4double COLLIMATOR_OUTER_X   = 1.5*m;                              // outer frame size
  static constexpr G4double COLLIMATOR_OUTER_Y   = 1.5*m;
  static constexpr G4double COLLIMATOR_HOLE_X    = MAGNET_APERTURE_X;                  // hole same size as magnet aperture
  static constexpr G4double COLLIMATOR_HOLE_Y    = MAGNET_APERTURE_Y;


  // ===== Spectrometer Arms =====
  static constexpr G4int    NUM_ARMS = 2;
  static constexpr std::array<G4double,NUM_ARMS> ARM_ANGLES = { -15*deg, 15*deg };
  static constexpr G4double ARM_DISTANCE_FROM_MAGNET_CENTER = 2.0*m;

  // Tracking planes per arm
  static constexpr G4int    DET_NPLANES = 4;
  static constexpr G4double DET_SPACING = 0.5*m;
  static constexpr G4double DET_THICKNESS = 0.30*mm;
  static constexpr G4double DET_HEIGHT    = 2.0*m;
  static constexpr std::array<G4double,DET_NPLANES> DET_WIDTHS = { 0.8*m, 0.9*m, 1.0*m, 1.1*m };

  // ===== Materials names =====
  static constexpr const char* MAT_WORLD    = "G4_AIR";
  static constexpr const char* MAT_TARGET   = "G4_Fe";
  static constexpr const char* MAT_MAGNET   = "G4_AIR";
  static constexpr const char* MAT_DETECTOR = "G4_Si";
  static constexpr const char* MAT_COLLIMATOR = "G4_W";
	

  // ===== Analysis output (ROOT with Geant4 analysis) =====
  static constexpr const char* OUT_FILE_BASENAME = "sim"; // "sim.root" will be created

  // ===== Run control =====
  static constexpr G4int DEFAULT_EVENTS = 1000;

} // namespace SimConfig
