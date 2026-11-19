void plot_bdl(){
    TString inName = "../build/sim.root";
    TFile *inFile = TFile::Open(inName);
    TTree *evntTree = (TTree*)inFile->Get("Events");

    TTree *outTree = (TTree*)inFile->Get("MagnetExit");

    TString outName = "output.root";
    TFile *outFile = new TFile(outName, "RECREATE");
    TString outTreeName = "Bdl";
    TTree *outTreeBdl = new TTree(outTreeName, "Bdl tree");
    Int_t eventID_evnt, eventID_out;
    Int_t nOutgoing;
    Double_t theta_cm, phi_cm, p_cm;
    Double_t theta_lab_plus, phi_lab_plus, p_lab_plus;
    Double_t theta_lab_minus, phi_lab_minus, p_lab_minus;
    Double_t beamE, beamX, beamY, beamZ;
    Double_t bdl_plus, bdl_minus;
    Double_t x_out, y_out, z_out;
    Int_t pdg_out;

    evntTree->SetBranchAddress("eventID", &eventID_evnt);
    evntTree->SetBranchAddress("theta_cm", &theta_cm);
    evntTree->SetBranchAddress("phi_cm", &phi_cm);
    evntTree->SetBranchAddress("p_cm", &p_cm);
    evntTree->SetBranchAddress("theta_lab_plus", &theta_lab_plus);
    evntTree->SetBranchAddress("phi_lab_plus", &phi_lab_plus);
    evntTree->SetBranchAddress("p_lab_plus", &p_lab_plus);
    evntTree->SetBranchAddress("theta_lab_minus", &theta_lab_minus);
    evntTree->SetBranchAddress("phi_lab_minus", &phi_lab_minus);
    evntTree->SetBranchAddress("p_lab_minus", &p_lab_minus);
    evntTree->SetBranchAddress("beamE", &beamE);
    evntTree->SetBranchAddress("beamX", &beamX);
    evntTree->SetBranchAddress("beamY", &beamY);
    evntTree->SetBranchAddress("beamZ", &beamZ);
    evntTree->SetBranchAddress("nOutgoing", &nOutgoing);

    outTree->SetBranchAddress("eventID", &eventID_out);
    outTree->SetBranchAddress("px", &x_out);
    outTree->SetBranchAddress("py", &y_out);
    outTree->SetBranchAddress("pz", &z_out);
    outTree->SetBranchAddress("pdg", &pdg_out);

    Double_t px_vtx_plus, py_vtx_plus, pz_vtx_plus, p_vtx_plus;
    Double_t px_vtx_minus, py_vtx_minus, pz_vtx_minus, p_vtx_minus;

    Double_t px_out_plus, py_out_plus, pz_out_plus, p_out_plus;
    Double_t px_out_minus, py_out_minus, pz_out_minus, p_out_minus;
    outTreeBdl->Branch("eventID", &eventID_evnt, "eventID/I");
    outTreeBdl->Branch("px_vtx_plus", &px_vtx_plus, "px_vtx_plus/D");
    outTreeBdl->Branch("py_vtx_plus", &py_vtx_plus, "py_vtx_plus/D");
    outTreeBdl->Branch("pz_vtx_plus", &pz_vtx_plus, "pz_vtx_plus/D");
    outTreeBdl->Branch("p_vtx_plus", &p_vtx_plus, "p_vtx_plus/D");
    outTreeBdl->Branch("px_vtx_minus", &px_vtx_minus, "px_vtx_minus/D");
    outTreeBdl->Branch("py_vtx_minus", &py_vtx_minus, "py_vtx_minus/D");
    outTreeBdl->Branch("pz_vtx_minus", &pz_vtx_minus, "pz_vtx_minus/D");
    outTreeBdl->Branch("p_vtx_minus", &p_vtx_minus, "p_vtx_minus/D");
    outTreeBdl->Branch("px_out_plus", &px_out_plus, "px_out_plus/D");
    outTreeBdl->Branch("py_out_plus", &py_out_plus, "py_out_plus/D");
    outTreeBdl->Branch("pz_out_plus", &pz_out_plus, "pz_out_plus/D");
    outTreeBdl->Branch("p_out_plus", &p_out_plus, "p_out_plus/D");
    outTreeBdl->Branch("px_out_minus", &px_out_minus, "px_out_minus/D");
    outTreeBdl->Branch("py_out_minus", &py_out_minus, "py_out_minus/D");
    outTreeBdl->Branch("pz_out_minus", &pz_out_minus, "pz_out_minus/D");
    outTreeBdl->Branch("p_out_minus", &p_out_minus, "p_out_minus/D");
    TH2D* hBdl_plus = new TH2D("hBdl_plus", "Bdl for positrons; p_{lab} (MeV/c); #delta p_{x}/p_{z}", 100, 0, 100, 100, -1, 1);
    TH2D* hBdl_minus = new TH2D("hBdl_minus", "Bdl for electrons; p_{lab} (MeV/c); #delta p_{x}/p_{z}", 100, 0, 100, 100, -1, 1);
    TH2D* hdpy_plus = new TH2D("hdpy_plus", "dpy for positrons; p_{lab} (MeV/c); #delta p_{y} (MeV/c)", 100, 0, 100, 100, -3, 3);
    TH2D* hdpy_minus = new TH2D("hdpy_minus", "dpy for electrons; p_{lab} (MeV/c); #delta p_{y} (MeV/c)", 100, 0, 100, 100, -3, 3);
    TH2D* hdpxz_plus = new TH2D("hdpxz_plus", "dpxz for positrons; p_{lab} (MeV/c); #delta p_{xz} (MeV/c)", 100, 0, 100, 100, -3, 3);
    TH2D* hdpxz_minus = new TH2D("hdpxz_minus", "dpxz for electrons; p_{lab} (MeV/c); #delta p_{xz} (MeV/c)", 100, 0, 100, 100, -3, 3);
    int iOut=0;
    int nEvnt = evntTree->GetEntries();
    int nOut = outTree->GetEntries();
    double pxz_vtx_plus=0, pxz_vtx_minus=0;
    double pxz_out_plus=0, pxz_out_minus=0;
    for(int iEvent=0; iEvent<nEvnt; ++iEvent){
        evntTree->GetEntry(iEvent);
        px_vtx_plus = p_lab_plus * std::sin(theta_lab_plus) * std::cos(phi_lab_plus);
        py_vtx_plus = p_lab_plus * std::sin(theta_lab_plus) * std::sin(phi_lab_plus);
        pz_vtx_plus = p_lab_plus * std::cos(theta_lab_plus);
        p_vtx_plus = p_lab_plus;
        pxz_vtx_plus= TMath::Sqrt(px_vtx_plus*px_vtx_plus+pz_vtx_plus*pz_vtx_plus);

        px_vtx_minus = p_lab_minus * std::sin(theta_lab_minus) * std::cos(phi_lab_minus);
        py_vtx_minus = p_lab_minus * std::sin(theta_lab_minus) * std::sin(phi_lab_minus);
        pz_vtx_minus = p_lab_minus * std::cos(theta_lab_minus);
        p_vtx_minus = p_lab_minus;
        pxz_vtx_minus= TMath::Sqrt(px_vtx_minus*px_vtx_minus+pz_vtx_minus*pz_vtx_minus);
        
        for (;iOut<nOut; ++iOut) {
            outTree->GetEntry(iOut);
            if (eventID_out != eventID_evnt) break;
            if (pdg_out == 11) { // electron
                px_out_minus = x_out;
                py_out_minus = y_out;
                pz_out_minus = z_out;
                p_out_minus = TMath::Sqrt(px_out_minus*px_out_minus + py_out_minus*py_out_minus + pz_out_minus*pz_out_minus);
                pxz_out_minus = TMath::Sqrt(px_out_minus*px_out_minus + pz_out_minus*pz_out_minus);
            } else if (pdg_out == -11) { // positron
                px_out_plus = x_out;
                py_out_plus = y_out;
                pz_out_plus = z_out;
                p_out_plus = TMath::Sqrt(px_out_plus*px_out_plus + py_out_plus*py_out_plus + pz_out_plus*pz_out_plus);
                pxz_out_plus = TMath::Sqrt(px_out_plus*px_out_plus  + pz_out_plus*pz_out_plus);
            }
        }
        double bdl_plus = (px_out_plus/pxz_out_plus - px_vtx_plus/pxz_vtx_plus);
        double bdl_minus = (px_out_minus/pxz_out_minus - px_vtx_minus/pxz_vtx_minus);
        hBdl_plus->Fill(pxz_vtx_plus, bdl_plus);
        hBdl_minus->Fill(pxz_vtx_minus, bdl_minus);
        hdpy_plus->Fill(pxz_vtx_plus, py_out_plus - py_vtx_plus);
        hdpy_minus->Fill(pxz_vtx_minus, py_out_minus - py_vtx_minus);
        hdpxz_plus->Fill(pxz_vtx_plus, p_out_plus - p_vtx_plus);
        hdpxz_minus->Fill(pxz_vtx_minus, p_out_minus - p_vtx_minus);
        outTreeBdl->Fill();
    }
    TF1* fBdl_plus = new TF1("fBdl_plus", "[0]/x", 0, 100);
    TF1* fBdl_minus = new TF1("fBdl_minus", "[0]/x", 0, 100);
    fBdl_plus->SetParameter(0, -7.5); // initial guess for Bdl
    fBdl_minus->SetParameter(0, 7.5); // initial guess for Bdl
    hBdl_plus->Fit(fBdl_plus, "R");
    hBdl_minus->Fit(fBdl_minus, "R");
    outFile->Write();
    outFile->Close();
}
