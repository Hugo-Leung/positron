#include "Actions.hh"
#include "PrimaryGeneratorAction.hh"
#include "DetectorConstruction.hh"
#include "UserData.hh"
#include "Constants.hh"

#include "G4Run.hh"
#include "G4Event.hh"
#include "G4Track.hh"
#include "G4Step.hh"
#include "G4AnalysisManager.hh"
#include "G4SystemOfUnits.hh"

using namespace SimConfig;

RunAction::RunAction() : G4UserRunAction() {}

void RunAction::BookAnalysis() {
  auto* man = G4AnalysisManager::Instance();
  man->SetVerboseLevel(1);
  man->SetDefaultFileType("root");          // Geant4 internal ROOT output
  man->OpenFile(OUT_FILE_BASENAME);         // creates "sim.root"

  // ---- Ntuple 0: Events ----
  man->CreateNtuple("Events", "Event summary");
  man->CreateNtupleIColumn("eventID");
  man->CreateNtupleDColumn("beamE"); // MeV
  man->CreateNtupleDColumn("beamX"); // mm
  man->CreateNtupleDColumn("beamY"); // mm
  man->CreateNtupleDColumn("beamZ"); // mm
  man->CreateNtupleDColumn("theta_cm");// rad
  man->CreateNtupleDColumn("phi_cm");//rad
  man->CreateNtupleDColumn("p_cm");// MeV
  man->CreateNtupleDColumn("theta_lab_plus");// rad
  man->CreateNtupleDColumn("phi_lab_plus");// rad
  man->CreateNtupleDColumn("p_lab_plus");// MeV
  man->CreateNtupleDColumn("theta_lab_minus");// rad
  man->CreateNtupleDColumn("phi_lab_minus");// rad
  man->CreateNtupleDColumn("p_lab_minus");// MeV
  man->CreateNtupleIColumn("nOutgoing");
  for (int i=0; i<NUM_ARMS*DET_NPLANES; ++i) {
    man->CreateNtupleIColumn(G4String("hits_")+std::to_string(i));
  }
  man->FinishNtuple();

  // ---- Ntuple 1: Outgoing (leaving target) ----
  man->CreateNtuple("Outgoing", "Particles leaving the target");
  man->CreateNtupleIColumn("eventID");
  man->CreateNtupleIColumn("trackID");
  man->CreateNtupleIColumn("pdg");
  man->CreateNtupleDColumn("E");   // MeV
  man->CreateNtupleDColumn("px");  // MeV
  man->CreateNtupleDColumn("py");
  man->CreateNtupleDColumn("pz");
  man->CreateNtupleDColumn("vx");  // mm
  man->CreateNtupleDColumn("vy");
  man->CreateNtupleDColumn("vz");
  man->FinishNtuple();

  // ---- Ntuple 2: Hits ----
  man->CreateNtuple("Hits", "Sensitive detector hits");
  man->CreateNtupleIColumn("eventID");
  man->CreateNtupleIColumn("armID");
  man->CreateNtupleIColumn("planeID");
  man->CreateNtupleIColumn("trackID");
  man->CreateNtupleIColumn("pdg");
  man->CreateNtupleDColumn("edep"); // MeV
  man->CreateNtupleDColumn("time"); // ns
  man->CreateNtupleDColumn("gx");   // mm (global relative to target center)
  man->CreateNtupleDColumn("gy");
  man->CreateNtupleDColumn("gz");
  man->CreateNtupleDColumn("lx");   // mm (local relative to plane center)
  man->CreateNtupleDColumn("ly");
  man->CreateNtupleDColumn("lz");
  man->FinishNtuple();

  // ---- Ntuple 3: MagnetExit (leaving magnet) ----
  man->CreateNtuple("MagnetExit", "Particles leaving the magnet");
  man->CreateNtupleIColumn("eventID");
  man->CreateNtupleIColumn("trackID");
  man->CreateNtupleIColumn("pdg");
  man->CreateNtupleDColumn("E");   // MeV
  man->CreateNtupleDColumn("px");  // MeV
  man->CreateNtupleDColumn("py");
  man->CreateNtupleDColumn("pz");
  man->CreateNtupleDColumn("x");   // mm (position relative to target center)
  man->CreateNtupleDColumn("y");
  man->CreateNtupleDColumn("z");
  man->FinishNtuple();
}

void RunAction::BeginOfRunAction(const G4Run*) {
  BookAnalysis();
}

void RunAction::EndOfRunAction(const G4Run*) {
  auto* man = G4AnalysisManager::Instance();
  man->Write();
  man->CloseFile();
}

EventAction::EventAction() : G4UserEventAction() {}

void EventAction::BeginOfEventAction(const G4Event* evt) {
  UserData::ResetEvent(evt->GetEventID());
}

void EventAction::EndOfEventAction(const G4Event* evt) {
  auto* man = G4AnalysisManager::Instance();
  const int nt = 0; // Events
  man->FillNtupleIColumn(nt, 0, UserData::gEvt.eventID);
  man->FillNtupleDColumn(nt, 1, UserData::gEvt.beamE_MeV);
  man->FillNtupleDColumn(nt, 2, UserData::gEvt.beamX_mm);
  man->FillNtupleDColumn(nt, 3, UserData::gEvt.beamY_mm);
  man->FillNtupleDColumn(nt, 4, UserData::gEvt.beamZ_mm);
  man->FillNtupleDColumn(nt, 5, UserData::gEvt.theta_cm);
  man->FillNtupleDColumn(nt, 6, UserData::gEvt.phi_cm);
  man->FillNtupleDColumn(nt, 7, UserData::gEvt.p_cm);
  man->FillNtupleDColumn(nt, 8, UserData::gEvt.theta_lab_plus);
  man->FillNtupleDColumn(nt, 9, UserData::gEvt.phi_lab_plus);
  man->FillNtupleDColumn(nt, 10, UserData::gEvt.p_lab_plus);
  man->FillNtupleDColumn(nt, 11, UserData::gEvt.theta_lab_minus);
  man->FillNtupleDColumn(nt, 12, UserData::gEvt.phi_lab_minus);
  man->FillNtupleDColumn(nt, 13, UserData::gEvt.p_lab_minus);
  man->FillNtupleIColumn(nt, 14, UserData::gEvt.nOutgoing);

  for (int i=0; i<NUM_ARMS*DET_NPLANES; ++i) {
    man->FillNtupleIColumn(nt, 15 + i, UserData::gEvt.hits[i]);
  }
  man->AddNtupleRow(nt);
}

SteppingAction::SteppingAction(const DetectorConstruction* det)
  : G4UserSteppingAction(), fDet(det) {}

void SteppingAction::UserSteppingAction(const G4Step* step) {
  auto* pre  = step->GetPreStepPoint();
  auto* post = step->GetPostStepPoint();
  if (!pre || !post) return;

  auto* prePV  = pre->GetPhysicalVolume();
  if (!prePV) return;

  const bool crossedBoundary  = (post->GetStepStatus() == fGeomBoundary);

  // ---- 1) Leaving TARGET boundary -> Outgoing ntuple ----
  const bool preInTarget = (prePV->GetName() == "TargetPV");
  if (preInTarget && crossedBoundary) {
    auto* trk = step->GetTrack();

    const int evtID    = UserData::gEvt.eventID;
    const int trackID  = trk->GetTrackID();
    const int pdg      = trk->GetDefinition()->GetPDGEncoding();

    // PDG filter: {e+, e−, p, n, gamma}
    const bool allowed =
      (pdg == 11)   || (pdg == -11) ||
      (pdg == 2212) || (pdg == 2112) || (pdg == 22);
    if (!allowed) return;

    const double E   = post->GetTotalEnergy();     // MeV
    const auto   p   = post->GetMomentum();        // MeV/c
    const auto   vtx = trk->GetVertexPosition();   // mm

    auto* man = G4AnalysisManager::Instance();
    const int nt = 1; // Outgoing

    man->FillNtupleIColumn(nt, 0, evtID);
    man->FillNtupleIColumn(nt, 1, trackID);
    man->FillNtupleIColumn(nt, 2, pdg);

    man->FillNtupleDColumn(nt, 3,  E/MeV);
    man->FillNtupleDColumn(nt, 4,  p.x()/MeV);
    man->FillNtupleDColumn(nt, 5,  p.y()/MeV);
    man->FillNtupleDColumn(nt, 6,  p.z()/MeV);

    man->FillNtupleDColumn(nt, 7,  vtx.x()/mm);
    man->FillNtupleDColumn(nt, 8,  vtx.y()/mm);
    man->FillNtupleDColumn(nt, 9,  vtx.z()/mm);

    man->AddNtupleRow(nt);

    UserData::IncOutgoing();
  }

  // ---- 2) Leaving MAGNET boundary -> MagnetExit ntuple ----
  const bool preInMagnet = (prePV->GetName() == "MagnetPV");
  if (preInMagnet && crossedBoundary) {
    auto* trk = step->GetTrack();

    const int evtID    = UserData::gEvt.eventID;
    const int trackID  = trk->GetTrackID();
    const int pdg      = trk->GetDefinition()->GetPDGEncoding();

    // PDG filter: {e+, e−, p, n, gamma}
    const bool allowed =
      (pdg == 11)   || (pdg == -11) ||
      (pdg == 2212) || (pdg == 2112) || (pdg == 22);
    if (!allowed) return;

    const double E   = post->GetTotalEnergy();     // MeV
    const auto   p   = post->GetMomentum();        // MeV/c

    // Exit position (post-step is exactly on boundary); store relative to target center
    const G4ThreeVector posWorld = post->GetPosition();
    const G4ThreeVector targetCenter(0.0, 0.0, TARGET_Z_CENTER);
    const G4ThreeVector posRelTarget = posWorld - targetCenter;

    auto* man = G4AnalysisManager::Instance();
    const int nt = 3; // MagnetExit

    man->FillNtupleIColumn(nt, 0, evtID);
    man->FillNtupleIColumn(nt, 1, trackID);
    man->FillNtupleIColumn(nt, 2, pdg);

    man->FillNtupleDColumn(nt, 3,  E/MeV);
    man->FillNtupleDColumn(nt, 4,  p.x()/MeV);
    man->FillNtupleDColumn(nt, 5,  p.y()/MeV);
    man->FillNtupleDColumn(nt, 6,  p.z()/MeV);

    man->FillNtupleDColumn(nt, 7,  posRelTarget.x()/mm);
    man->FillNtupleDColumn(nt, 8,  posRelTarget.y()/mm);
    man->FillNtupleDColumn(nt, 9,  posRelTarget.z()/mm);

    man->AddNtupleRow(nt);
  }
}

ActionInitialization::ActionInitialization(const DetectorConstruction* det)
  : fDet(det) {}

void ActionInitialization::Build() const {
  SetUserAction(new PrimaryGeneratorAction());
  SetUserAction(new RunAction());
  SetUserAction(new EventAction());
  SetUserAction(new SteppingAction(fDet));
}

