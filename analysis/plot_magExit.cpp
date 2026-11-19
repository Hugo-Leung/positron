void plot_magExit(){
    TString inName = "../build/sim.root";
    TFile* inFile = TFile::Open(inName);
    
    TString outName = "magExit.root";
    TFile* outFile = new TFile(outName, "RECREATE");

    TTree* eventTree = (TTree*)inFile->Get("Events");
    TTree* magnetExitTree = (TTree*)inFile->Get("MagnetExit");

    TH2D* hThrown_cm_angle = new TH2D("hThrown_cm_angle", "Thrown Particles in CM Frame;#theta_{cm} (deg);#phi_{cm} (deg)", 180, 0, 180, 360, -180, 180);
    TH2D* hAccepted_cm_angle = new TH2D("hAccepted_cm_angle", "Accepted Particles in CM Frame;#theta_{cm} (deg);#phi_{cm} (deg)", 180, 0, 180, 360, -180, 180);

    TH2D* hAccepted_plab_x = new TH2D("hAccepted_plab_x","Accepted Particles pLab;p_{lab}(MeV);x(mm)",110,0,110, 200,-2000,2000);

    int event_id, mag_event_id;
    eventTree->SetBranchAddress("eventID", &event_id);
    magnetExitTree->SetBranchAddress("eventID", &mag_event_id);
    double event_theta_cm, event_phi_cm;
    eventTree->SetBranchAddress("theta_cm", &event_theta_cm);
    eventTree->SetBranchAddress("phi_cm", &event_phi_cm);
    double event_p_lab_plus, event_p_lab_minus;
    eventTree->SetBranchAddress("p_lab_plus", &event_p_lab_plus); 
    eventTree->SetBranchAddress("p_lab_minus", &event_p_lab_minus); 
    double mag_x, mag_y, mag_z;
    magnetExitTree->SetBranchAddress("x", &mag_x);
    magnetExitTree->SetBranchAddress("y", &mag_y);
    magnetExitTree->SetBranchAddress("z", &mag_z);
    double mag_px, mag_py, mag_pz;
    magnetExitTree->SetBranchAddress("px", &mag_px);
    magnetExitTree->SetBranchAddress("py", &mag_py);
    magnetExitTree->SetBranchAddress("pz", &mag_pz);
    int nHits[8];
    for(int i=0; i<8; i++){
        eventTree->SetBranchAddress(Form("hits_%d", i), &nHits[i]);
    }

    int nEntries = eventTree->GetEntries();
    int nMagnetExitEntries = magnetExitTree->GetEntries();
    int iMagnetExit = 0;
    for (int i=0; i<nEntries; i++) {
        eventTree->GetEntry(i);
        int nParticles=0;
        int nPassed=0;
        int nHitsTotal = 0;
        for(int j=0; j<8; j++){
            nHitsTotal += nHits[j];
        }
        while(magnetExitTree->GetEntry(iMagnetExit) ){
            if(mag_event_id > event_id){
                break;
            }else if (mag_event_id < event_id){
                iMagnetExit++;
                continue;
            }
            iMagnetExit++;
        
            if(mag_event_id == event_id){
                if ( mag_z<1010){
                    nPassed++;
                }
            }
            
        }
        hThrown_cm_angle->Fill(event_theta_cm*TMath::RadToDeg(), event_phi_cm*TMath::RadToDeg());
        if(nPassed>0&&nParticles==0 && nHitsTotal>4){
            hAccepted_cm_angle->Fill(event_theta_cm*TMath::RadToDeg(), event_phi_cm*TMath::RadToDeg());
            hAccepted_plab_x->Fill(event_p_lab_plus,mag_x); 
        }
    }
    outFile->cd();
    hThrown_cm_angle->Write();
    hAccepted_cm_angle->Write();
    hAccepted_plab_x->Write();
    outFile->Close();
}