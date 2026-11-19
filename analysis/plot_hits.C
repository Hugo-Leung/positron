void plot_hits(){
    TString inName = "../build/sim.root";
    TString outName = "out_hits.root";
    
    TFile *inFile = new TFile(inName);

    TTree *evntTree = (TTree*)inFile->Get("Events");
    TTree *hitTree = (TTree*)inFile->Get("Hits");
    TTree *magTree = (TTree*)inFile->Get("MagnetExit");

    Int_t eventID_evnt, eventID_hit, eventID_mag;
    Int_t armID_hit, planeID_hit;
    Int_t pdg_hit;
    Int_t nhits[8];
    Double_t gx, gy, gz;
    Double_t lx, ly, lz;

    Double_t theta_cm, phi_cm, p_cm;

    evntTree->SetBranchAddress("eventID", &eventID_evnt);
    evntTree->SetBranchAddress("theta_cm", &theta_cm);
    evntTree->SetBranchAddress("phi_cm", &phi_cm);
    evntTree->SetBranchAddress("p_cm", &p_cm);

    hitTree->SetBranchAddress("eventID", &eventID_hit);
    hitTree->SetBranchAddress("armID", &armID_hit);
    hitTree->SetBranchAddress("planeID", &planeID_hit);
    hitTree->SetBranchAddress("pdg",&pdg_hit);
    hitTree->SetBranchAddress("gx", &gx);
    hitTree->SetBranchAddress("gy", &gy);
    hitTree->SetBranchAddress("gz", &gz);
    hitTree->SetBranchAddress("lx", &lx);
    hitTree->SetBranchAddress("ly", &ly);
    hitTree->SetBranchAddress("lz", &lz);

    Double_t mag_x, mag_y, mag_z;
    Int_t mag_pdg;
    magTree->SetBranchAddress("eventID", &eventID_mag);
    magTree->SetBranchAddress("x",&mag_x);
    magTree->SetBranchAddress("y",&mag_y);
    magTree->SetBranchAddress("z",&mag_z);
    magTree->SetBranchAddress("pdg",&mag_pdg);

    for(int i=0;i<8;i++){
        evntTree->SetBranchAddress(Form("hits_%d",i),&(nhits[i]));
    }


    TFile *outFile = new TFile(outName, "recreate");

    double theta_cm_min[7] = {60, 70, 80, 90, 110, 120, 40};
    double theta_cm_max[7] = {70, 80, 90, 110, 120, 130, 140};
    int pdg_code[2]={-11,11};
    TH2D* h_hit[2][4][7][2];
    TH2D* h_hit_local[2][4][7][2];
    
    for(int i_arm=0; i_arm<2; i_arm++){
        for(int i_plane=0; i_plane<4; i_plane++){
            for(int i_theta=0; i_theta<7; i_theta++){
                for(int i_pdg=0; i_pdg<2; i_pdg++){
                    h_hit[i_arm][i_plane][i_theta][i_pdg] = new TH2D(Form("h_hits_arm%d_plane%d_theta%d_pdg%d", i_arm, i_plane, i_theta, i_pdg), Form("Global hit position arm %d plane %d (%.1f < #theta_{cm} < %.1f) PDG=%d",i_arm, i_plane, theta_cm_min[i_theta], theta_cm_max[i_theta],pdg_code[i_pdg]), 1000, -3000, 3000, 1000, -1000, 1000);
                    h_hit_local[i_arm][i_plane][i_theta][i_pdg] = new TH2D(Form("h_hits_local_arm%d_plane%d_theta%d_pdg%d", i_arm, i_plane, i_theta, i_pdg), Form("Local hit position arm %d plane %d (%.1f < #theta_{cm} < %.1f) PDG=%d",i_arm, i_plane, theta_cm_min[i_theta], theta_cm_max[i_theta],pdg_code[i_pdg]), 1000, -1000, 1000, 1000, -1000, 1000);
                }
            }
        }
    }
    TH2D* h_magExit[7][2];
    for(int i_theta=0; i_theta<7; i_theta++){
        for(int i_pdg=0; i_pdg<2; i_pdg++){
            h_magExit[i_theta][i_pdg]= new TH2D(Form("h_magExit_theta%d_pdg%d", i_theta, i_pdg), Form("Focal plane position (%.1f < #theta_{cm} < %.1f) PDG=%d;x_{fp}(mm);y_{fp}(mm)", theta_cm_min[i_theta], theta_cm_max[i_theta],pdg_code[i_pdg]), 1000, -1500, 1500, 1000, -500, 500);
        }
    }
    TH2D* h_accept = new TH2D("h_accept", "Accepted events; #theta_{cm} (deg); #phi_{cm} (deg)",180,0, 180,180, -180,180);

    int iHit=0, iMag=0;
    int nEvnt = evntTree->GetEntries();
    int nHit = hitTree->GetEntries();
    int nMag = magTree->GetEntries();
    TCut hitCuts = "hits_0>=1&&hits_1>=1&&hits_2>=1&&hits_3>=1";
    hitCuts = hitCuts&&"hits_4>=1&&hits_5>=1&&hits_6>=1&&hits_7>=1";
    evntTree->Draw("phi_cm*180/pi:theta_cm*180/pi>>h_accept",hitCuts);
    for(int iEvnt=0; iEvnt<nEvnt; iEvnt++){
        if(iEvnt%100==0)
            cout<<"Processing event "<<iEvnt<<"/"<<nEvnt<<"\r"<<flush;
        evntTree->GetEntry(iEvnt);
        for(; iMag<nMag;iMag++){
            magTree->GetEntry(iMag);
            if(eventID_mag > eventID_evnt) break;
            if(eventID_mag < eventID_evnt) continue;
            int pdg_bin=-1;
            for (int i_pdg=0; i_pdg<2; i_pdg++){
                if(mag_pdg==pdg_code[i_pdg]){
                    pdg_bin=i_pdg;            
                }
            }
            if(pdg_bin==-1){
                continue;
            }
            for(int i=0; i<7; i++){
                if(theta_cm>=theta_cm_min[i]*TMath::DegToRad ()&&theta_cm<theta_cm_max[i]*TMath::DegToRad ()){
                    h_magExit[i][pdg_bin]->Fill(mag_x, mag_y);
                }
            }
        }
        if (nhits[0]<1&&nhits[1]<1&&nhits[2]<1&&nhits[3]<1) continue;
        if (nhits[4]<1&&nhits[5]<1&&nhits[6]<1&&nhits[7]<1) continue;
        for(;iHit<nHit; ++iHit){
            hitTree->GetEntry(iHit);
            if(eventID_hit > eventID_evnt) break;
            if(eventID_hit < eventID_evnt) continue;
            int pdg_bin=-1;
            for (int i_pdg=0; i_pdg<2; i_pdg++){
                if(pdg_hit==pdg_code[i_pdg]){
                    pdg_bin=i_pdg;            
                }
            }
            if(pdg_bin==-1){
                continue;
            }
            for(int i=0; i<7; i++){
                if(theta_cm>=theta_cm_min[i]*TMath::DegToRad ()&&theta_cm<theta_cm_max[i]*TMath::DegToRad ()){
                    h_hit[armID_hit][planeID_hit][i][pdg_bin]->Fill(gx,gy);
                    h_hit_local[armID_hit][planeID_hit][i][pdg_bin]->Fill(lx,ly);
                }
            }
        }
    }

    outFile->Write();
    outFile->Close();

}