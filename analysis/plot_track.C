#include <Vector3D.h>
double 


double fit_single_arm(std::vector<ROOT::Math::XYZVector> hit, ROOT::Math::PxPyPzE4D mom, ROOT::Math::XYZVector vtx){
    
}

double chisq_single(std::vector<ROOT::Math::XYZVector> hit, std::vector<double> state){
    double q_over_p=state[0];
    double theta = state[1];
    double phi = state[2];
    double vx=state[3];
    double vy=state[4];
    double vz=state[5];

    for (int i=0; i<4){
        
    }
}

void plot_track(){
    TString inName = "../build/sim.root";

    TString outName = "track.root"

}