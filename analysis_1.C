#include <fstream>
#include <string>
#include <iostream>
#include <vector>

#include "TFile.h"
#include "TTree.h"
#include "TH1D.h"
#include "TCanvas.h"
#include "TGraph.h"
#include "TLegend.h"
#include "TAxis.h"
#include "TH2.h"
#include "TStyle.h"

#include <sstream>

using namespace std;

void analysis_1()
{
    //------------- add your ROOT file -------------

    TFile *file = TFile::Open("NEW_mu_abs_70_20gap.root", "READ"); 
   //TFile *file = TFile::Open("Output0_t0.root", "READ"); 


//------------- Get the TTree of the file -------------

    TTree *tree = (TTree *)file->Get("Edep");


//------------- Define variables in order to associate them with branchess from the TTree -------------

    Double_t particleMomentum = 0.0; 

    int Hit = 0;

    Double_t bar_copy_A = 0.0;
    Double_t bar_copy_B = 0.0;

    Double_t coor_x_a = 0.0;
    Double_t coor_z_a = 0.0;
    Double_t coor_x_b = 0.0;
    Double_t coor_z_b = 0.0;

    Double_t angle_a = 0.0;
    Double_t angle_b = 0.0;


    Double_t total_energy_deposition = 0.0;
    Double_t total_dEdx = 0.0;
    int total_detected_gammas = 0.0;
    Double_t total_generated_gammas = 0.0;
   

    Double_t total_edep_layer_A = 0.0;
    Double_t total_edep_layer_B = 0.0;

    Double_t total_dEdx_layer_A = 0.0;
    Double_t total_dEdx_layer_B = 0.0;

    Double_t total_detected_photons_layer_A = 0.0;
    Double_t total_detected_photons_layer_B = 0.0;

    Double_t total_generated_photons_layer_A = 0.0;
    Double_t total_generated_photons_layer_B = 0.0;


//------------- Link the variables with branchess  -------------

    tree->SetBranchAddress("Particle_Momentum_GeV", &particleMomentum); 
    tree->SetBranchAddress("HIT_particle_passed_both_layers", &Hit);

    tree->SetBranchAddress("Copy_num_Bar_Traversed_A", &bar_copy_A);
    tree->SetBranchAddress("Copy_num_Bar_Traversed_B", &bar_copy_B);


    tree->SetBranchAddress("Position_x_Detected_On_Layer_A", &coor_x_a);
    tree->SetBranchAddress("Position_z_Detected_On_Layer_A", &coor_z_a);
    tree->SetBranchAddress("Position_x_Detected_On_Layer_B", &coor_x_b);
    tree->SetBranchAddress("Position_z_Detected_On_Layer_B", &coor_z_b);

    tree->SetBranchAddress("Angle_respect_y_A", &angle_a);                 // angle respect to Y axis   
    tree->SetBranchAddress("Angle_respect_y_B", &angle_b);

//================ TOTAL PER LAYER ==========================
    tree->SetBranchAddress("total_edep_on_A", &total_edep_layer_A);
    tree->SetBranchAddress("total_edep_on_B", &total_edep_layer_B);

    tree->SetBranchAddress("Total_dEdx_A", &total_dEdx_layer_A);
    tree->SetBranchAddress("Total_dEdx_B", &total_dEdx_layer_B);

    tree->SetBranchAddress("Total_Detected_Photons_A", &total_detected_photons_layer_A);
    tree->SetBranchAddress("Total_Detected_Photons_B", &total_detected_photons_layer_B);

    tree->SetBranchAddress("Total_Generated_Photons_A", &total_generated_photons_layer_A);
    tree->SetBranchAddress("Total_Generated_Photons_B", &total_generated_photons_layer_B);


//================ TOTAL  ==========================
    tree->SetBranchAddress("Total_Energy_Deposition", &total_energy_deposition);
    tree->SetBranchAddress("Total_dEdx", &total_dEdx);
    tree->SetBranchAddress("Total_Photons_Detected", &total_detected_gammas);
    tree->SetBranchAddress("Total_Photons_Generated", &total_generated_gammas);



//=============================================================== Bethe-Bloch Curvature ===============================================================

/* Here I plot the total energy loss vs the particle momentum in terms of MeV because it was multiplied by 2 cm
 and density of BC-404. Here I defined two plots, one with dots and the other with density.*/



//                                        TOTAL energy depostion vs p_t dots


TCanvas* canva_1 = new TCanvas("canva_1",                               
    "Transverse Momentum [GeV] vs Total Energy Deposition [MeV] with Absorber for Muons", 
    1600, 1200);

TGraph* graph_1 = new TGraph();


graph_1->SetMarkerStyle(20);
graph_1->SetMarkerColor(kBlue);
graph_1->SetMarkerSize(0.4);


// Counter for points in the graph
Int_t nPoints = 0;

//===========================================
Long64_t nEntries = tree->GetEntries(); //===
//===========================================

for (Long64_t i = 0; i < nEntries; i++) {
tree->GetEntry(i);


if ( total_energy_deposition > 0) {
graph_1->SetPoint(nPoints, particleMomentum, total_energy_deposition);
nPoints++;
}
}

graph_1->Draw("AP"); 

// Set titles                                                                         
graph_1->SetTitle("Transverse Momentum [GeV] vs Total Energy Deposition [MeV] with absorber Muons");
graph_1->GetXaxis()->SetTitle("Particle Momentum [GeV]");
graph_1->GetYaxis()->SetTitle("Total Energy Deposition [MeV]");


canva_1->SetGrid();
canva_1->Update();
canva_1->Draw();



//                                              p_t VS Total Energy Loss (TH2D) 


TCanvas* canva_bethe_mu_si = new TCanvas("canva_2", "Transverse Momentum [GeV] vs Total Energy Deposition [MeV] with Absorber for Muons", 1600, 1200);
TH2D *edepmuon_abs = new TH2D("edepmuon_abs", "Muons Transverse Momentun [GeV] vs Total Deposited Energy [MeV] for Muons with absorber ",250, 0.1, 2.5, 250, 0, 20);
tree->Draw("Total_Energy_Deposition:Particle_Momentum_GeV>>edepmuon_abs", "Total_Energy_Deposition > 0","COLZ");

edepmuon_abs->SetTitle("Transverse Momentum [GeV] vs Total Energy Deposition [MeV] with Absorber for Muons");
edepmuon_abs->GetXaxis()->SetTitle("Particle Momentum [GeV]");
edepmuon_abs->GetYaxis()->SetTitle("Total Energy Deposition [MeV]");

canva_bethe_mu_si->SetGrid();
edepmuon_abs->Draw("COLZ");
canva_bethe_mu_si->Update();
canva_bethe_mu_si->Update();
canva_bethe_mu_si->Draw();



//------------------------------------------------ p_t vs Energy Loss layer A dots ------------------------------------------------

TCanvas* canva_3 = new TCanvas("canva_3",                               
    "Transverse Momentum [GeV] vs Total Energy Deposition [MeV] with Absorber for Muons in Layer A", 
    1600, 1200);

TGraph* graph_3 = new TGraph();


graph_3->SetMarkerStyle(20);
graph_3->SetMarkerColor(kRed);
graph_3->SetMarkerSize(0.4);


for (Long64_t i = 0; i < nEntries; i++) {
tree->GetEntry(i);

if ( total_edep_layer_A >= 0) {
graph_3->SetPoint(nPoints, particleMomentum, total_edep_layer_A);
nPoints++;
}
}

graph_3->Draw("AP"); 

// Set titles                                                                         
graph_3->SetTitle("Transverse Momentum [GeV] vs Total Energy Deposition [MeV] with absorber Muons for layer A");
graph_3->GetXaxis()->SetTitle("Particle Momentum [GeV]");
graph_3->GetYaxis()->SetTitle("Total Energy Deposition [MeV]");


canva_3->SetGrid();
canva_3->Update();
canva_3->Draw();



//                                           p_t VS  Energy Loss in layer A (TH2D) 


TCanvas* canva_bethe_mu_si_A = new TCanvas("canva_4", "Transverse Momentum [GeV] vs Total Energy Deposition [MeV] with Absorber for Muons for layer A", 1600, 1200);
TH2D *edepmuon_abs_A = new TH2D("edepmuon_abs_A", "Muons Transverse Momentun [GeV] vs Total Deposited Energy [MeV] for Muons with absorber for layer A",250, 0.1, 2.5, 250, 0, 13);
tree->Draw("total_edep_on_A:Particle_Momentum_GeV>>edepmuon_abs_A", "total_edep_on_A > 0","COLZ");

edepmuon_abs_A->SetTitle("Transverse Momentum [GeV] vs Total Energy Deposition [MeV] with Absorber for Muons for layer A");
edepmuon_abs_A->GetXaxis()->SetTitle("Particle Momentum [GeV]");
edepmuon_abs_A->GetYaxis()->SetTitle("Total Energy Deposition [MeV]");

canva_bethe_mu_si_A->SetGrid();
edepmuon_abs_A->Draw("COLZ");
canva_bethe_mu_si_A->Update();
canva_bethe_mu_si_A->Update();
canva_bethe_mu_si_A->Draw();




//------------------------------------------------ p_t vs Energy Loss layer B dots ------------------------------------------------

TCanvas* canva_5 = new TCanvas("canva_5",                               
    "Transverse Momentum [GeV] vs Total Energy Deposition [MeV] with Absorber for Muons in Layer B", 
    1600, 1200);

TGraph* graph_5 = new TGraph();


graph_5->SetMarkerStyle(20);
graph_5->SetMarkerColor(kViolet);
graph_5->SetMarkerSize(0.4);


for (Long64_t i = 0; i < nEntries; i++) {
tree->GetEntry(i);

if ( total_edep_layer_B >= 0) {
graph_5->SetPoint(nPoints, particleMomentum, total_edep_layer_B);
nPoints++;
}
}

graph_5->Draw("AP"); 

// Set titles                                                                         
graph_5->SetTitle("Transverse Momentum [GeV] vs Total Energy Deposition [MeV] with absorber Muons for layer B");
graph_5->GetXaxis()->SetTitle("Particle Momentum [GeV]");
graph_5->GetYaxis()->SetTitle("Total Energy Deposition [MeV]");


canva_5->SetGrid();
canva_5->Update();
canva_5->Draw();



//                                           p_t VS  Energy Loss in layer B (TH2D) 


TCanvas* canva_bethe_mu_si_B = new TCanvas("canva_6", "Transverse Momentum [GeV] vs Total Energy Deposition [MeV] with Absorber for Muons for layer B", 1600, 1200);
TH2D *edepmuon_abs_B = new TH2D("edepmuon_abs_B", "Muons Transverse Momentun [GeV] vs Total Deposited Energy [MeV] for Muons with absorber for layer B",250, 0.1, 2.5, 250, 0, 13);
tree->Draw("total_edep_on_B:Particle_Momentum_GeV>>edepmuon_abs_B", "total_edep_on_B > 0","COLZ");

edepmuon_abs_B->SetTitle("Transverse Momentum [GeV] vs Total Energy Deposition [MeV] with Absorber for Muons for layer B");
edepmuon_abs_B->GetXaxis()->SetTitle("Particle Momentum [GeV]");
edepmuon_abs_B->GetYaxis()->SetTitle("Total Energy Deposition [MeV]");

canva_bethe_mu_si_B->SetGrid();
edepmuon_abs_B->Draw("COLZ");
canva_bethe_mu_si_B->Update();
canva_bethe_mu_si_B->Update();
canva_bethe_mu_si_B->Draw();



//================================================  TOTAL HITS  ========================================================
TCanvas *Hit1 = new TCanvas("Hit1", "Hits on the module", 1600, 1200);
TH1D *hit1 = new TH1D("hit1", "Hits on module", 2, 0,2);
hit1->SetLineColor(kGreen);
hit1->SetFillColor(kGreen);
hit1->SetFillStyle(3001);



double_t counter_hits = 0;


    for (Long64_t i = 0; i < nEntries; ++i) {
       tree->GetEntry(i);
       hit1->Fill(Hit); 

        counter_hits += Hit; 
       
    }
    cout <<""<<  endl;
    cout<<"TOTAL HITS: "<< counter_hits <<endl;

hit1->GetXaxis()->SetTitle("Hit");
hit1->GetYaxis()->SetTitle("Entries");

hit1->Draw("HIST");

Hit1->SetGrid();
Hit1->Update();


//================================================  EFFICIENCY with HITS  ========================================================
vector<int> momentumCounts(10, 0);                
vector<int> HitCounts(10, 0);

std::vector<double> momentumEdges = { 0.10, 0.34, 0.58, 0.82, 1.06, 1.30, 1.54, 1.78, 2.02, 2.26, 2.50};


for (Long64_t i = 0; i < nEntries; ++i) {

    tree->GetEntry(i);
    int momentumRange = -1;


     for (int j = 0; j < 10; ++j) {
        if (particleMomentum >= momentumEdges[j] && particleMomentum < momentumEdges[j+1]) {
            momentumRange = j;
            break;
            }
        }
        momentumCounts[momentumRange]++;
        //GammaSum[momentumRange] += total_detected_gammas;
        //GammaGeneratedSum[momentumRange] += total_generated_gammas;
    

    if(Hit == 1){
        HitCounts[momentumRange]++;
    }
}
//===========================================
    vector<Double_t> xValues;           //===
//===========================================
    vector<Double_t> yValues;

    cout<< "\n MUONES CON ABSORBER \n" <<endl;
    cout << "Resultados: Hits por rango de momento.\n";

    for (size_t i = 0; i < HitCounts.size(); ++i) {
        Double_t momento = (i * 0.24) + 0.1 ;
        xValues.push_back(momento);

        int HITS = HitCounts[i];
        double_t EFF = ( static_cast<Double_t>(HITS)  /  momentumCounts[i] ) * 100;
        yValues.push_back(EFF);

        cout << "Rango " << i + 1 << " (" << (i * 0.24) + 0.1 << " GeV - " << ((i + 1) * 0.24) + 0.1
             << " GeV):     " << HitCounts[i] << " hits,        " << momentumCounts[i] << "  momentos  en el rango. " 
             << "       Eficiencia:     " << EFF << " %. " << endl;   
    }
cout << "\n"<< endl;


//......................................  EFFICIENCY PLOT  ...................................... 

    TCanvas* canvas_7 = new TCanvas("Efficiency_canvas_7", "Efficiency vs Transverse Momentum for muons with absorber", 1600, 1200);
    TGraph* SiAbs = new TGraph(xValues.size(), &xValues[0], &yValues[0]);
    //TGraph* NoAbs = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
    SiAbs->SetTitle("Efficiency vs Transverse Momentum for Muons with absorber");
    SiAbs->SetMarkerStyle(20);
    SiAbs->SetMarkerColor(kRed); 
    SiAbs->SetMarkerSize(3);
    SiAbs->GetXaxis()->SetTitle("Momentum [GeV/c]");
  
    SiAbs->GetYaxis()->SetTitle("Efficiency [%]");

    SiAbs->Draw("AP");

    //NoAbs->SetMarkerStyle(21);
    //NoAbs->SetMarkerColor(kBlue);
    
    //NoAbs->Draw("P SAME");

    // Añadir leyenda
    TLegend* legend = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend->AddEntry(SiAbs, "WITH ABSORBER", "lp");
    //legend->AddEntry(NoAbs, "NO ABSORBER", "lp");
    legend->Draw();

    canvas_7->SetGrid();
    canvas_7->Update();



//================================================  MEAN ENERGY  ========================================================
 vector<Double_t> edep(10, 0); 
 vector<Double_t> edep_A(10, 0);
 vector<Double_t> edep_B(10, 0);

 for (Long64_t i = 0; i < nEntries; ++i) {

    tree->GetEntry(i);
    int momentumRange = -1;

    for (int j = 0; j < 10; ++j) {
        if (particleMomentum >= momentumEdges[j] && particleMomentum < momentumEdges[j+1]) {
            momentumRange = j;
            break;
            }
        }
        if(Hit == 1){
        edep[momentumRange]+= total_energy_deposition;
        }  
        edep_A[momentumRange] += total_edep_layer_A;
        edep_B[momentumRange] += total_edep_layer_B;
    }

vector<Double_t> yValues_mean_energy;
for (int i = 0; i < 10; ++i) {
        double avgEnergy = (HitCounts[i] > 0) ? edep[i] / HitCounts[i] : 0.0;
        yValues_mean_energy.push_back(avgEnergy);
         
         cout << "Rango " << i + 1 << " (" << (i * 0.24) + 0.1 << " GeV - " << ((i + 1) * 0.24) + 0.1
             << " GeV):     " << HitCounts[i] << " hits,        " << edep[i] << "  suma de energia depositada. " 
             << "       Promedio:     " << avgEnergy << " MeV " << endl; 
    }
cout << "\n"<< endl; 

//------------------------------------------------------------------------------------------------------------------
vector<Double_t> yValues_mean_energy_A;
for (int i = 0; i < 10; ++i) {
        double avgEnergy_A = (HitCounts[i] > 0) ? edep_A[i] / HitCounts[i] : 0.0;
        yValues_mean_energy_A.push_back(avgEnergy_A);
         
         cout << "Rango " << i + 1 << " (" << (i * 0.24) + 0.1 << " GeV - " << ((i + 1) * 0.24) + 0.1
             << " GeV):     " << HitCounts[i] << " hits,        " << edep_A[i] << "  suma de energia depositada en A. " 
             << "       Promedio:     " << avgEnergy_A << " MeV " << endl; 
    }
cout << "\n"<< endl; 

//------------------------------------------------------------------------------------------------------------------
vector<Double_t> yValues_mean_energy_B;
for (int i = 0; i < 10; ++i) {
        double avgEnergy_B = (HitCounts[i] > 0) ? edep_B[i] / HitCounts[i] : 0.0;
        yValues_mean_energy_B.push_back(avgEnergy_B);
        
         
         cout << "Rango " << i + 1 << " (" << (i * 0.24) + 0.1 << " GeV - " << ((i + 1) * 0.24) + 0.1
             << " GeV):     " << HitCounts[i] << " hits,        " << edep_B[i] << "  suma de energia depositada en B. " 
             << "       Promedio:     " << avgEnergy_B << " MeV " << endl; 
    }
cout << "\n"<< endl; 



//...................................|  MEAN ENERGY PLOTS (TOTAL, for A and for B) |...................................

TCanvas* canvas_8 = new TCanvas("average_edep_canvas_8", "Average Energy Loss vs Transverse Momentum for muons with absorber", 1600, 1200);
    TGraph* graph_8 = new TGraph(xValues.size(), &xValues[0], &yValues_mean_energy[0]);
    //TGraph* NoAbs = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
    graph_8->SetTitle("Average Energy Loss vs Transverse Momentum for Muons with absorber");
    graph_8->SetMarkerStyle(22);
    graph_8->SetMarkerColor(kBlue-2); 
    graph_8->SetMarkerSize(3);
    graph_8->GetXaxis()->SetTitle("Momentum [GeV]");
  
    graph_8->GetYaxis()->SetTitle("Average Energy Loss [MeV]");

    graph_8->Draw("AP");

    //NoAbs->SetMarkerStyle(21);
    //NoAbs->SetMarkerColor(kBlue);
    
    //NoAbs->Draw("P SAME");

    // Añadir leyenda
    TLegend* legend_8 = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend_8->AddEntry(graph_8, "WITH ABSORBER", "lp");
    //legend->AddEntry(NoAbs, "NO ABSORBER", "lp");
    legend_8->Draw();

    canvas_8->SetGrid();
    canvas_8->Update();



TCanvas* canvas_9 = new TCanvas("average_edep_canvas_9", "Average Energy Loss vs Transverse Momentum for muons with absorber in Layer A", 1600, 1200);
    TGraph* graph_9 = new TGraph(xValues.size(), &xValues[0], &yValues_mean_energy_A[0]);
    //TGraph* NoAbs = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
    graph_9->SetTitle("Average Energy Loss vs Transverse Momentum for Muons with absorber  in Layer A");
    graph_9->SetMarkerStyle(22);
    graph_9->SetMarkerColor(kRed+2); 
    graph_9->SetMarkerSize(1.5);
    graph_9->GetXaxis()->SetTitle("Momentum [GeV]");
  
    graph_9->GetYaxis()->SetTitle("Average Energy Loss in Layer A [MeV]");

    graph_9->Draw("AP");

    //NoAbs->SetMarkerStyle(21);
    //NoAbs->SetMarkerColor(kBlue);
    
    //NoAbs->Draw("P SAME");

    // Añadir leyenda
    TLegend* legend_9 = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend_9->AddEntry(graph_9, "WITH ABSORBER", "lp");
    //legend->AddEntry(NoAbs, "NO ABSORBER", "lp");
    legend_9->Draw();

    canvas_9->SetGrid();
    canvas_9->Update();



TCanvas* canvas_10 = new TCanvas("average_edep_canvas_10", "Average Energy Loss vs Transverse Momentum for muons with absorber  in Layer B", 1600, 1200);
    TGraph* graph_10 = new TGraph(xValues.size(), &xValues[0], &yValues_mean_energy_B[0]);
    //TGraph* NoAbs = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
    graph_10->SetTitle("Average Energy Loss vs Transverse Momentum for Muons with absorber in Layer B");
    graph_10->SetMarkerStyle(22);
    graph_10->SetMarkerColor(kViolet-6); 
    graph_10->SetMarkerSize(1.5);
    graph_10->GetXaxis()->SetTitle("Momentum [GeV]");
  
    graph_10->GetYaxis()->SetTitle("Average Energy Loss in Layer B [MeV]");

    graph_10->Draw("AP");

    //NoAbs->SetMarkerStyle(21);
    //NoAbs->SetMarkerColor(kBlue);
    
    //NoAbs->Draw("P SAME");

    // Añadir leyenda
    TLegend* legend_10 = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend_10->AddEntry(graph_10, "WITH ABSORBER", "lp");
    //legend->AddEntry(NoAbs, "NO ABSORBER", "lp");
    legend_10->Draw();

    canvas_10->SetGrid();
    canvas_10->Update();


//===================================================== TOTAL DETECTED PHOTONS  ======================================================

TCanvas *canvas_11 = new TCanvas("canvas_11", "Histogram Total Detected Photons for Muons with absorber", 1600, 1200);
TH1D *photons_detected = new TH1D("Total_detected_photons", "Total detected photons for muons with absorber", 97, 0,5000);

photons_detected->SetLineColor(kGreen);
photons_detected->SetFillColor(kGreen);
photons_detected->SetFillStyle(3001);



for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_detected_gammas > 0 ){
    photons_detected->Fill(total_detected_gammas);  
    }   
}
photons_detected->SetTitle("Total detected photons with absorber 70 cm thick  Muons");
photons_detected->GetXaxis()->SetTitle("Photons");
photons_detected->GetYaxis()->SetTitle("Entries");

photons_detected->Draw("HIST");

canvas_11->SetGrid();
canvas_11->Update();


//================================ TOTAL GENERATED PHOTONS ================================

TCanvas *canvas_12 = new TCanvas("canvas_12", "Histogram Total Generated Photons Absorber 70 cm muons", 1600, 1200);
TH1D *photons_generated = new TH1D("Total_generated_photons", "Total generated photons muons", 92, 0,220000);

photons_generated->SetLineColor(kBlue);
photons_generated->SetFillColor(kBlue);
photons_generated->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_generated_gammas > 0 ){
    photons_generated->Fill(total_generated_gammas);  
    }   
}

photons_generated->SetTitle("Total generated photons with absorber 70 cm thick  Muons");
photons_generated->GetXaxis()->SetTitle("Photons");
photons_generated->GetYaxis()->SetTitle("Entries");

photons_generated->Draw("HIST");

canvas_12->SetGrid();
canvas_12->Update();



//=====================================================  [A] TOTAL DETECTED PHOTONS  ======================================================

TCanvas *canvas_13 = new TCanvas("canvas_13", "Histogram Total Detected Photons for Muons with absorber in layer A", 1600, 1200);
TH1D *photons_detected_A = new TH1D("Total_detected_photons", "Total detected photons for muons with absorber in layer A", 92, 0,3500);

photons_detected_A->SetLineColor(kCyan+3);
photons_detected_A->SetFillColor(kCyan+3);
photons_detected_A->SetFillStyle(3004);



for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_detected_photons_layer_A > 0 ){
    photons_detected_A->Fill(total_detected_photons_layer_A);  
    }   
}
photons_detected_A->SetTitle("Total detected photons with absorber 70 cm thick Muons in layer A");
photons_detected_A->GetXaxis()->SetTitle("Photons");
photons_detected_A->GetYaxis()->SetTitle("Entries");

photons_detected_A->Draw("HIST");

canvas_13->SetGrid();
canvas_13->Update();


//================================================  [A] TOTAL GENERATED PHOTONS  ========================================================

TCanvas *canvas_14 = new TCanvas("canvas_14", "Histogram Total Generated Photons Absorber 70 cm muons  in layer A", 1600, 1200);
TH1D *photons_generated_A = new TH1D("Total_generated_photons", "Total generated photons muons  in layer A", 92, 0,140000);

photons_generated_A->SetLineColor(kMagenta+2);
photons_generated_A->SetFillColor(kMagenta+2);
photons_generated_A->SetFillStyle(3005);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_generated_photons_layer_A > 0 ){
    photons_generated_A->Fill(total_generated_photons_layer_A);  
    }   
}

photons_generated_A->SetTitle("Total generated photons with absorber 70 cm thick Muons in layer A");
photons_generated_A->GetXaxis()->SetTitle("Photons");
photons_generated_A->GetYaxis()->SetTitle("Entries");

photons_generated_A->Draw("HIST");

canvas_14->SetGrid();
canvas_14->Update();


//=====================================================  [B] TOTAL DETECTED PHOTONS  ======================================================

TCanvas *canvas_15 = new TCanvas("canvas_15", "Histogram Total Detected Photons for Muons with absorber in layer B", 1600, 1200);
TH1D *photons_detected_B = new TH1D("Total_detected_photons", "Total detected photons for muons with absorber in layer B", 92, 0,4600);

photons_detected_B->SetLineColor(kOrange+7);
photons_detected_B->SetFillColor(kOrange+7);
photons_detected_B->SetFillStyle(3009);



for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_detected_photons_layer_B > 0 ){
    photons_detected_B->Fill(total_detected_photons_layer_B);  
    }   
}
photons_detected_B->SetTitle("Total detected photons with absorber 70 cm thick Muons in layer B");
photons_detected_B->GetXaxis()->SetTitle("Photons");
photons_detected_B->GetYaxis()->SetTitle("Entries");

photons_detected_B->Draw("HIST");

canvas_15->SetGrid();
canvas_15->Update();


//================================  [B] TOTAL GENERATED PHOTONS  ================================

TCanvas *canvas_16 = new TCanvas("canvas_16", "Histogram Generated Photons Absorber 70 cm muons in layer B", 1600, 1200);
TH1D *photons_generated_B = new TH1D("Total_generated_photons", "Generated photons in layer B for muons", 91, 0,160000);

photons_generated_B->SetLineColor(kAzure-5);
photons_generated_B->SetFillColor(kAzure-5);
photons_generated_B->SetFillStyle(3010);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_generated_photons_layer_B > 0 ){
    photons_generated_B->Fill(total_generated_photons_layer_B);  
    }   
}

photons_generated_B->SetTitle("Total generated photons with absorber 70 cm thick Muons in layer B");
photons_generated_B->GetXaxis()->SetTitle("Photons");
photons_generated_B->GetYaxis()->SetTitle("Entries");

photons_generated_B->Draw("HIST");

canvas_16->SetGrid();
canvas_16->Update();



//======================================  TOTAL / AVERAGE PHOTONS DETECTION / GENERATION VS MOMENTUM  =========================================

//--------------- TOTAL detected photons vs momentun DOTS ----------------------------------------------------------------
TCanvas* canva_17 = new TCanvas("canvas_17",                               
    "Total detected photons  vs Momentum [GeV/c] with Absorber for Muons", 
    1600, 1200);

TGraph* graph_17 = new TGraph();


graph_17->SetMarkerStyle(20);
graph_17->SetMarkerColor(kBlue);
graph_17->SetMarkerSize(0.4);


// Counter for points in the graph
//Int_t nPoints = 0;


//Long64_t nEntries = tree->GetEntries();

for (Long64_t i = 0; i < nEntries; i++) {
tree->GetEntry(i);


if ( total_detected_gammas > 0) {
graph_17->SetPoint(nPoints, particleMomentum, total_detected_gammas);
nPoints++;
}
}

graph_17->Draw("AP"); 

// Set titles                                                                         
graph_17->SetTitle("Total detected photons vs Momentum [GeV/c] with absorber Muons");
graph_17->GetXaxis()->SetTitle("Particle Momentum [GeV/c]");
graph_17->GetYaxis()->SetTitle("Total Detected Photons");


canva_17->SetGrid();
canva_17->Update();
canva_17->Draw();


//                                              TOTAL detected photons vs momentun (TH2D) 


TCanvas* canvas_18 = new TCanvas("canva_18", "Total detected photons  vs Momentum [GeV/c] with Absorber for Muons", 1600, 1200);
TH2D *graph_18 = new TH2D("graph_18", "Total detected photons  vs Momentum [GeV/c] with Absorber for Muons",400, 0.1, 2.5, 400, 0, 5000);
tree->Draw("Total_Photons_Detected:Particle_Momentum_GeV>>graph_18", "Total_Photons_Detected > 0","COLZ");

graph_18->SetTitle("Total detected photons vs Momentum [GeV/c] with Absorber for Muons");
graph_18->GetXaxis()->SetTitle("Particle Momentum [GeV/c]");
graph_18->GetYaxis()->SetTitle("Total detected photons");

canvas_18->SetGrid();
graph_18->Draw("COLZ");
canvas_18->Update();
canvas_18->Update();
canvas_18->Draw();



//------------------------------------------------- TOTAL generated photons vs momentun DOTS ----------------------------------------------------------------
TCanvas* canva_19 = new TCanvas("canvas_19",                               
    "Total genrated photons vs Momentum [GeV/c] with Absorber for Muons", 
    1600, 1200);

TGraph* graph_19 = new TGraph();


graph_19->SetMarkerStyle(20);
graph_19->SetMarkerColor(kAzure+7);
graph_19->SetMarkerSize(0.4);



for (Long64_t i = 0; i < nEntries; i++) {
tree->GetEntry(i);


if ( total_generated_gammas > 0) {
graph_19->SetPoint(nPoints, particleMomentum, total_generated_gammas);
nPoints++;
}
}

graph_19->Draw("AP"); 

// Set titles                                                                         
graph_19->SetTitle("Total generated photons vs Momentum [GeV/c] with absorber Muons");
graph_19->GetXaxis()->SetTitle("Particle Momentum [GeV/c]");
graph_19->GetYaxis()->SetTitle("Total Generated Photons");


canva_19->SetGrid();
canva_19->Update();
canva_19->Draw();


//                                              TOTAL generated photons vs momentun (TH2D) 


TCanvas* canvas_20 = new TCanvas("canvas_20", "Total generated photons vs Momentum [GeV/c] with Absorber for Muons", 1600, 1200);
TH2D *graph_20 = new TH2D("graph_20", "Total generated photons vs Momentum [GeV/c] with Absorber for Muons",400, 0.1, 2.5, 400, 0, 220000);
tree->Draw("Total_Photons_Generated:Particle_Momentum_GeV>>graph_20", "Total_Photons_Generated > 0","COLZ");

graph_20->SetTitle("TotalGenerated photons vs Momentum [GeV/c] with Absorber for Muons");
graph_20->GetXaxis()->SetTitle("Particle Momentum [GeV/c]");
graph_20->GetYaxis()->SetTitle("Total generatedted photons");

canvas_20->SetGrid();
graph_20->Draw("COLZ");
canvas_20->Update();
canvas_20->Update();
canvas_20->Draw();


//-------------------------------------------------|  [A] TOTAL detected photons vs momentun DOTS  |----------------------------------------------------------------
TCanvas* canva_21 = new TCanvas("canvas_21",                               
    "Total detected photons vs Momentum [GeV/c] with Absorber for Muons in Layer A", 
    1600, 1200);

TGraph* graph_21 = new TGraph();


graph_21->SetMarkerStyle(33);
graph_21->SetMarkerColor(kRed-7);
graph_21->SetMarkerSize(0.4);



for (Long64_t i = 0; i < nEntries; i++) {
tree->GetEntry(i);


if ( total_detected_photons_layer_A > 0) {
graph_21->SetPoint(nPoints, particleMomentum, total_detected_photons_layer_A);
nPoints++;
}
}

graph_21->Draw("AP"); 

// Set titles                                                                         
graph_21->SetTitle("Total detected photons vs Momentum [GeV/c] with absorber Muons in layer A");
graph_21->GetXaxis()->SetTitle("Particle Momentum [GeV/c]");
graph_21->GetYaxis()->SetTitle("Total Detected Photons");


canva_21->SetGrid();
canva_21->Update();
canva_21->Draw();


//                                              |  [A] TOTAL detected photons vs momentun (TH2D)  |


TCanvas* canvas_22 = new TCanvas("canvas_22", "Total detected photons vs Momentum [GeV/c] with Absorber for Muons in Layer A", 1600, 1200);
TH2D *graph_22 = new TH2D("graph_22", "Total detected photons vs Momentum [GeV/c] with Absorber for Muons in layer A",500, 0.1, 2.5, 500, 0, 3500);
tree->Draw("Total_Detected_Photons_A:Particle_Momentum_GeV>>graph_22", "Total_Detected_Photons_A > 0","COLZ");

graph_22->SetTitle("Total detected photons vs Momentum [GeV/c] with Absorber for Muons in layer A");
graph_22->GetXaxis()->SetTitle("Particle Momentum [GeV/c]");
graph_22->GetYaxis()->SetTitle("Total detected photons in layer A");

canvas_22->SetGrid();
graph_22->Draw("COLZ");
canvas_22->Update();
canvas_22->Update();
canvas_22->Draw();


//-------------------------------------------------|  [A] TOTAL generated photons vs momentun DOTS  |----------------------------------------------------------------
TCanvas* canva_23 = new TCanvas("canvas_23",                               
    "Total generated photons vs Momentum [GeV/c] with Absorber for Muons in Layer A", 
    1600, 1200);

TGraph* graph_23 = new TGraph();


graph_23->SetMarkerStyle(33);
graph_23->SetMarkerColor(kPink+8);
graph_23->SetMarkerSize(0.4);



for (Long64_t i = 0; i < nEntries; i++) {
tree->GetEntry(i);


if ( total_generated_photons_layer_A > 0) {
graph_23->SetPoint(nPoints, particleMomentum, total_generated_photons_layer_A);
nPoints++;
}
}

graph_23->Draw("AP"); 

// Set titles                                                                         
graph_23->SetTitle("Total generated photons vs Momentum [GeV/c] with absorber Muons in layer A");
graph_23->GetXaxis()->SetTitle("Particle Momentum [GeV/c]");
graph_23->GetYaxis()->SetTitle("Total generated Photons");


canva_23->SetGrid();
canva_23->Update();
canva_23->Draw();


//                                              |  [A] TOTAL generated photons vs momentun (TH2D)  |


TCanvas* canvas_24 = new TCanvas("canvas_24", "Total generated photons vs Momentum [GeV/c] with Absorber for Muons in Layer A", 1600, 1200);
TH2D *graph_24 = new TH2D("graph_24", "Total generated photons vs Momentum [GeV/c] with Absorber for Muons in layer A",500, 0.1, 2.5, 500, 0, 140000);
tree->Draw("Total_Generated_Photons_A:Particle_Momentum_GeV>>graph_24", "Total_Generated_Photons_A > 0","COLZ");

graph_24->SetTitle("Total generated photons vs Momentum [GeV/c] with Absorber for Muons in layer A");
graph_24->GetXaxis()->SetTitle("Particle Momentum [GeV/c]");
graph_24->GetYaxis()->SetTitle("Total generated photons in layer A");

canvas_24->SetGrid();
graph_24->Draw("COLZ");
canvas_24->Update();
canvas_24->Update();
canvas_24->Draw();



//-------------------------------------------------|  [B] TOTAL detected photons vs momentun DOTS  |----------------------------------------------------------------
TCanvas* canva_25 = new TCanvas("canvas_25",                               
    "Total detected photons vs Momentum [GeV/c] with Absorber for Muons in Layer B", 
    1600, 1200);

TGraph* graph_25 = new TGraph();


graph_25->SetMarkerStyle(33);
graph_25->SetMarkerColor(kRed-7);
graph_25->SetMarkerSize(0.4);



for (Long64_t i = 0; i < nEntries; i++) {
tree->GetEntry(i);


if ( total_detected_photons_layer_B > 0) {
graph_25->SetPoint(nPoints, particleMomentum, total_detected_photons_layer_B);
nPoints++;
}
}

graph_25->Draw("AP"); 

// Set titles                                                                         
graph_25->SetTitle("Total detected photons vs Momentum [GeV/c] with absorber Muons in layer B");
graph_25->GetXaxis()->SetTitle("Particle Momentum [GeV/c]");
graph_25->GetYaxis()->SetTitle("Total Detected Photons");


canva_25->SetGrid();
canva_25->Update();
canva_25->Draw();


//                                              |  [B] TOTAL detected photons vs momentun (TH2D)  |


TCanvas* canvas_26 = new TCanvas("canvas_26", "Total detected photons vs Momentum [GeV/c] with Absorber for Muons in Layer B", 1600, 1200);
TH2D *graph_26 = new TH2D("graph_26", "Total detected photons vs Momentum [GeV/c] with Absorber for Muons in layer B",600, 0.1, 2.5, 600, 0, 4600);
tree->Draw("Total_Detected_Photons_B:Particle_Momentum_GeV>>graph_26", "Total_Detected_Photons_B > 0","COLZ");

graph_26->SetTitle("Total detected photons vs Momentum [GeV/c] with Absorber for Muons in layer B");
graph_26->GetXaxis()->SetTitle("Particle Momentum [GeV/c]");
graph_26->GetYaxis()->SetTitle("Total detected photons in layer B");

canvas_26->SetGrid();
graph_26->Draw("COLZ");
canvas_26->Update();
canvas_26->Update();
canvas_26->Draw();


//-------------------------------------------------|  [B] TOTAL generated photons vs momentun DOTS  |----------------------------------------------------------------
TCanvas* canva_27 = new TCanvas("canvas_27",                               
    "Total generated photons vs Momentum [GeV/c] with Absorber for Muons in Layer B", 
    1600, 1200);

TGraph* graph_27 = new TGraph();


graph_27->SetMarkerStyle(33);
graph_27->SetMarkerColor(kBlue-4);
graph_27->SetMarkerSize(0.4);



for (Long64_t i = 0; i < nEntries; i++) {
tree->GetEntry(i);


if ( total_generated_photons_layer_B > 0) {
graph_27->SetPoint(nPoints, particleMomentum, total_generated_photons_layer_B);
nPoints++;
}
}

graph_27->Draw("AP"); 

// Set titles                                                                         
graph_27->SetTitle("Total generated photons vs Momentum [GeV/c] with absorber Muons in layer B");
graph_27->GetXaxis()->SetTitle("Particle Momentum [GeV/c]");
graph_27->GetYaxis()->SetTitle("Total generated Photons");


canva_27->SetGrid();
canva_27->Update();
canva_27->Draw();


//                                              |  [B] TOTAL generated photons vs momentun (TH2D)  |


TCanvas* canvas_28 = new TCanvas("canvas_28", "Total generated photons vs Momentum [GeV/c] with Absorber for Muons in Layer B", 1600, 1200);
TH2D *graph_28 = new TH2D("graph_28", "Total generated photons vs Momentum [GeV/c] with Absorber for Muons in layer B",600, 0.1, 2.5, 600, 0, 150000);
tree->Draw("Total_Generated_Photons_B:Particle_Momentum_GeV>>graph_28", "Total_Generated_Photons_B > 0","COLZ");

graph_28->SetTitle("Total generated photons vs Momentum [GeV/c] with Absorber for Muons in layer B");
graph_28->GetXaxis()->SetTitle("Particle Momentum [GeV/c]");
graph_28->GetYaxis()->SetTitle("Total generated photons in layer B");

canvas_28->SetGrid();
graph_28->Draw("COLZ");
canvas_28->Update();
canvas_28->Update();
canvas_28->Draw();






//================================================  AVERAGE DETECTED & GENERATED PHOTONS  ========================================================
vector<Double_t> total_detected(20, 0); 
vector<Double_t> total_detected_A(20, 0);
vector<Double_t> total_detected_B(20, 0);

vector<Double_t> total_generated(20, 0); 
vector<Double_t> total_generated_A(20, 0);
vector<Double_t> total_generated_B(20, 0);

vector<int> HitCounts_II(20, 0);

std::vector<double> momentumEdges_II = {0.10, 0.22, 0.34, 0.46, 0.58, 0.7, 0.82, 0.94, 1.06, 1.18, 1.30, 1.42, 1.54, 1.66, 1.78, 1.9, 2.02, 2.14, 2.26, 2.38, 2.50};


for (Long64_t i = 0; i < nEntries; ++i) {

   tree->GetEntry(i);
   int momentumRange = -1;

   for (int j = 0; j < 20; ++j) {
       if (particleMomentum >= momentumEdges_II[j] && particleMomentum < momentumEdges_II[j+1]) {
           momentumRange = j;
           break;
           }

       }
       if(Hit == 1){
        HitCounts_II[momentumRange]++;
       total_detected[momentumRange]+= total_detected_gammas;
       total_generated[momentumRange]+= total_generated_gammas;
       }  

       total_detected_A[momentumRange] += total_detected_photons_layer_A;
       total_generated_A[momentumRange] += total_generated_photons_layer_A;

       total_detected_B[momentumRange] += total_detected_photons_layer_B;
       total_generated_B[momentumRange] += total_generated_photons_layer_B;
   }



vector<Double_t> yValues_avg_detected;
vector<Double_t> yValues_avg_generated;
//===========================================
vector<Double_t> xValues_II;           //===
//===========================================



cout << "=========|  PROMEDIOS FOTONES DETECTADOS Y GENERADOS TOTALES  |=========" << endl;
cout << "\n"<< endl;

for (int i = 0; i < 20; ++i) {

    Double_t momento = (i * 0.12) + 0.1 ;
        xValues_II.push_back(momento);

       double avgDetec = (HitCounts_II[i] > 0) ? total_detected[i] / HitCounts_II[i] : 0.0;
       yValues_avg_detected.push_back(avgDetec);
        
        cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV - " << ((i + 1) * 0.12) + 0.1
            << " GeV):     " << HitCounts_II[i] << " hits,        " << total_detected[i] << "  suma de fotones detectados. " 
            << "       Promedio:     " << avgDetec << " fotones detectados " << endl; 
   }
cout << "\n"<< endl; 


for (int i = 0; i < 20; ++i) {

       double avgGener = (HitCounts_II[i] > 0) ? total_generated[i] / HitCounts_II[i] : 0.0;
       yValues_avg_generated.push_back(avgGener);
        
        cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV - " << ((i + 1) * 0.12) + 0.1
            << " GeV):     " << HitCounts_II[i] << " hits,        " << total_generated[i] << "  suma de fotones generados. " 
            << "       Promedio:     " << avgGener << " fotones generados" << endl; 
   }
cout << "\n"<< endl; 




//------------------------------------------------------------------------------------------------------------------
vector<Double_t> yValues_avg_detected_A;
vector<Double_t> yValues_avg_generated_A;
cout << "=========|  [A] PROMEDIOS FOTONES DETECTADOS Y GENERADOS TOTALES  |=========" << endl;
cout << "\n"<< endl;

for (int i = 0; i < 20; ++i) {

       double avgDetec_A = (HitCounts_II[i] > 0) ? total_detected_A[i] / HitCounts_II[i] : 0.0;
       yValues_avg_detected_A.push_back(avgDetec_A);
        
        cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV - " << ((i + 1) * 0.12) + 0.1
            << " GeV):     " << HitCounts_II[i] << " hits,        " << total_detected_A[i] << "  suma de fotones detectados en A. " 
            << "       Promedio:     " << avgDetec_A << " fotones detectados en A. " << endl; 
   }
cout << "\n"<< endl; 


for (int i = 0; i < 20; ++i) {

       double avgGener_A = (HitCounts_II[i] > 0) ? total_generated_A[i] / HitCounts_II[i] : 0.0;
       yValues_avg_generated_A.push_back(avgGener_A);
        
        cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV - " << ((i + 1) * 0.12) + 0.1
            << " GeV):     " << HitCounts_II[i] << " hits,        " << total_generated_A[i] << "  suma de fotones generados en A. " 
            << "       Promedio:     " << avgGener_A << " fotones generados en A" << endl; 
   }
cout << "\n"<< endl;




//------------------------------------------------------------------------------------------------------------------
vector<Double_t> yValues_avg_detected_B;
vector<Double_t> yValues_avg_generated_B;
cout << "=========|  [B] PROMEDIOS FOTONES DETECTADOS Y GENERADOS TOTALES  |=========" << endl;
cout << "\n"<< endl;

for (int i = 0; i < 20; ++i) {

       double avgDetec_B = (HitCounts_II[i] > 0) ? total_detected_B[i] / HitCounts_II[i] : 0.0;
       yValues_avg_detected_B.push_back(avgDetec_B);
        
        cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV - " << ((i + 1) * 0.12) + 0.1
            << " GeV):     " << HitCounts_II[i] << " hits,        " << total_detected_B[i] << "  suma de fotones detectados en B. " 
            << "       Promedio:     " << avgDetec_B << " fotones detectados en B. " << endl; 
   }
cout << "\n"<< endl; 


for (int i = 0; i < 20; ++i) {

       double avgGener_B = (HitCounts_II[i] > 0) ? total_generated_B[i] / HitCounts_II[i] : 0.0;
       yValues_avg_generated_B.push_back(avgGener_B);
        
        cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV - " << ((i + 1) * 0.12) + 0.1
            << " GeV):     " << HitCounts_II[i] << " hits,        " << total_generated_B[i] << "  suma de fotones generados en B. " 
            << "       Promedio:     " << avgGener_B << " fotones generados en B" << endl; 
   }
cout << "\n"<< endl;



//...................................|  AVERAGE DETECTED / GENERATED PHOTONS PLOTS (TOTAL, for A and for B) |...................................


//Average total detected

TCanvas* canvas_29 = new TCanvas("canvas_29", "Average total detected photons vs Transverse Momentum for muons with absorber", 1600, 1200);
   TGraph* graph_29 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_avg_detected[0]);
   //TGraph* NoAbs = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
   graph_29->SetTitle("Average total detected photons vs Transverse Momentum for Muons with absorber");
   graph_29->SetMarkerStyle(22);
   graph_29->SetMarkerColor(kTeal+9); 
   graph_29->SetMarkerSize(3);
   graph_29->GetXaxis()->SetTitle("Momentum [GeV/c]");
 
   graph_29->GetYaxis()->SetTitle("Average detected photons");

   graph_29->Draw("AP");

   //NoAbs->SetMarkerStyle(21);
   //NoAbs->SetMarkerColor(kBlue);
   
   //NoAbs->Draw("P SAME");

   // Añadir leyenda
   TLegend* legend_29 = new TLegend(0.7, 0.7, 0.9, 0.9);
   legend_29->AddEntry(graph_29, "WITH ABSORBER", "lp");
   //legend->AddEntry(NoAbs, "NO ABSORBER", "lp");
   legend_29->Draw();

   canvas_29->SetGrid();
   canvas_29->Update();



//Average total generated

TCanvas* canvas_30 = new TCanvas("canvas_30", "Average total generated photons vs Transverse Momentum for muons with absorber", 1600, 1200);
   TGraph* graph_30 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_avg_generated[0]);
   //TGraph* NoAbs = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
   graph_30->SetTitle("Average total generated photons vs Transverse Momentum for Muons with absorber");
   graph_30->SetMarkerStyle(23);
   graph_30->SetMarkerColor(kGreen-7); 
   graph_30->SetMarkerSize(3);
   graph_30->GetXaxis()->SetTitle("Momentum [GeV/c]");
 
   graph_30->GetYaxis()->SetTitle("Average generated photons");

   graph_30->Draw("AP");

   //NoAbs->SetMarkerStyle(21);
   //NoAbs->SetMarkerColor(kBlue);
   
   //NoAbs->Draw("P SAME");

   // Añadir leyenda
   TLegend* legend_30 = new TLegend(0.7, 0.7, 0.9, 0.9);
   legend_30->AddEntry(graph_30, "WITH ABSORBER", "lp");
   //legend->AddEntry(NoAbs, "NO ABSORBER", "lp");
   legend_30->Draw();

   canvas_30->SetGrid();
   canvas_30->Update();



//Average detected | A |

TCanvas* canvas_31 = new TCanvas("canvas_31", "Average detected photons vs Transverse Momentum for muons with absorber in Layer A", 1600, 1200);
TGraph* graph_31 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_avg_detected_A[0]);
//TGraph* NoAbs = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
graph_31->SetTitle("Average detected photons vs Transverse Momentum for Muons with absorber in A");
graph_31->SetMarkerStyle(34);
graph_31->SetMarkerColor(kRed-4); 
graph_31->SetMarkerSize(1.5);
graph_31->GetXaxis()->SetTitle("Momentum [GeV/c]");

graph_31->GetYaxis()->SetTitle("Average detected photons in A");

graph_31->Draw("AP");

//NoAbs->SetMarkerStyle(21);
//NoAbs->SetMarkerColor(kBlue);

//NoAbs->Draw("P SAME");

TLegend* legend_31 = new TLegend(0.7, 0.7, 0.9, 0.9);
legend_31->AddEntry(graph_31, "WITH ABSORBER", "lp");
//legend->AddEntry(NoAbs, "NO ABSORBER", "lp");
legend_31->Draw();

canvas_31->SetGrid();
canvas_31->Update();


//Average generated | A |

TCanvas* canvas_32 = new TCanvas("canvas_32", "Average generated photons vs Transverse Momentum for muons with absorber in Layer A", 1600, 1200);
TGraph* graph_32 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_avg_generated_A[0]);
//TGraph* NoAbs = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
graph_32->SetTitle("Average generated photons vs Transverse Momentum for Muons with absorber in A");
graph_32->SetMarkerStyle(43);
graph_32->SetMarkerColor(kOrange+8); 
graph_32->SetMarkerSize(1.5);
graph_32->GetXaxis()->SetTitle("Momentum [GeV/c]");

graph_32->GetYaxis()->SetTitle("Average generated photons in A");

graph_32->Draw("AP");

//NoAbs->SetMarkerStyle(21);
//NoAbs->SetMarkerColor(kBlue);

//NoAbs->Draw("P SAME");

TLegend* legend_32 = new TLegend(0.7, 0.7, 0.9, 0.9);
legend_32->AddEntry(graph_32, "WITH ABSORBER", "lp");
//legend->AddEntry(NoAbs, "NO ABSORBER", "lp");
legend_32->Draw();

canvas_32->SetGrid();
canvas_32->Update();



//Average detected | B |

TCanvas* canvas_33 = new TCanvas("canvas_33", "Average detected photons vs Transverse Momentum for muons with absorber in Layer B", 1600, 1200);
TGraph* graph_33 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_avg_detected_B[0]);
//TGraph* NoAbs = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
graph_33->SetTitle("Average detected photons vs Transverse Momentum for Muons with absorber in B");
graph_33->SetMarkerStyle(33);
graph_33->SetMarkerColor(kMagenta+2); 
graph_33->SetMarkerSize(1.5);
graph_33->GetXaxis()->SetTitle("Momentum [GeV/c]");

graph_33->GetYaxis()->SetTitle("Average detected photons in B");

graph_33->Draw("AP");

//NoAbs->SetMarkerStyle(21);
//NoAbs->SetMarkerColor(kBlue);

//NoAbs->Draw("P SAME");

TLegend* legend_33 = new TLegend(0.7, 0.7, 0.9, 0.9);
legend_33->AddEntry(graph_33, "WITH ABSORBER", "lp");
//legend->AddEntry(NoAbs, "NO ABSORBER", "lp");
legend_33->Draw();

canvas_33->SetGrid();
canvas_33->Update();


//Average generated | B |

TCanvas* canvas_34 = new TCanvas("canvas_34", "Average generated photons vs Transverse Momentum for muons with absorber in Layer B", 1600, 1200);
TGraph* graph_34 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_avg_generated_B[0]);
//TGraph* NoAbs = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
graph_34->SetTitle("Average generated photons vs Transverse Momentum for Muons with absorber in B");
graph_34->SetMarkerStyle(47);
graph_34->SetMarkerColor(kViolet+8); 
graph_34->SetMarkerSize(1.5);
graph_34->GetXaxis()->SetTitle("Momentum [GeV/c]");

graph_34->GetYaxis()->SetTitle("Average generated photons in B");

graph_34->Draw("AP");

//NoAbs->SetMarkerStyle(21);
//NoAbs->SetMarkerColor(kBlue);

//NoAbs->Draw("P SAME");

TLegend* legend_34 = new TLegend(0.7, 0.7, 0.9, 0.9);
legend_34->AddEntry(graph_34, "WITH ABSORBER", "lp");
//legend->AddEntry(NoAbs, "NO ABSORBER", "lp");
legend_34->Draw();

canvas_34->SetGrid();
canvas_34->Update();



//=============================================|  EFFICIENCY  |=============================================

TCanvas *canvas_35 = new TCanvas("canva_35", "photons analysis", 800, 600);
TH1F* photons = new TH1F("photons", "Photon Detection Efficiency;Efficiency;Events", 100, 0, 7.6);
photons->SetMarkerStyle(20);       // Style 20 is a solid circle
photons->SetMarkerSize(0.2);       // Make the markers larger
photons->SetLineWidth(2); 
photons->SetLineColor(kTeal+2);
photons->SetFillColor(kTeal+2);
photons->SetFillStyle(3010);

for (Long64_t i = 0; i < nEntries; ++i) {
     tree->GetEntry(i);
    if ( total_generated_gammas > 0 && total_detected_gammas > 0){
        double effi = (total_detected_gammas /total_generated_gammas)*100; 
        photons->Fill(effi);
    }
}
photons->Scale(1.0 / photons->GetEntries());
photons->GetYaxis()->SetTitle("Probability");

photons->Draw("E");

canvas_35->SetGrid();
canvas_35->Update();





//_________________________________________________________________________________________________________________
vector<Double_t> yValues_eff_photons;

for(int i =0; i< 20; ++i){ 
   if ( yValues_avg_generated[i] > 0){
    double eff_photons = (yValues_avg_detected[i] / yValues_avg_generated[i]) * 100;
    yValues_eff_photons.push_back(eff_photons);
    } else {
        double eff = 0;
        yValues_eff_photons.push_back(eff);
        }
    
}

TCanvas *canvas_36 = new TCanvas("canva_36", "photons analysis", 800, 600);
TGraph* photons_2 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_eff_photons[0] );
photons_2->SetMarkerStyle(20);    
photons_2->SetMarkerSize(2);      
photons_2->SetMarkerColor(kTeal+2);
photons_2->GetXaxis()->SetTitle("Momentum [GeV/c]");
photons_2->GetYaxis()->SetTitle("Efficiency of photons [%]");

photons_2->Draw("AP");

canvas_36->SetGrid();
canvas_36->Update();




/*TCanvas* canva_ = new TCanvas("canva_", "relation Photons generated vs detected for  muons absorber 70cm", 1600, 1200);

TGraph* graph_ = new TGraph();

graph_photons->SetMarkerStyle(3);
graph_photons->SetLineWidth(2);
graph_photons->SetMarkerColor(kBlue);
graph_photons->SetMarkerSize(0.5);


// Counter for points in the graph
Int_t nPoints = 0;

// Loop over entries and fill the graph

for (Long64_t i = 0; i < nEntries; i++) {
    tree->GetEntry(i);
    
    // Apply your cuts: momentum >= 0.05 and energy > 0
    if (total_detected_gammas > 0 && total_generated_gammas > 0) {
        graph_photons->SetPoint(nPoints, total_generated_gammas, total_detected_gammas);
        nPoints++;
    }
}
// Draw the graph
graph_photons->Draw("AP");  // "A" for axis, "P" for points

// Set titles                                                                           //
graph_photons->SetTitle("Total generated Photons vs detected Photons for Muons 2 GeV/c with absorber 60 cm");
graph_photons->GetXaxis()->SetTitle("generated Photons");
graph_photons->GetYaxis()->SetTitle("detected Photons");

// Set axis ranges if needed
canva_rel->SetGrid();
canva_rel->Update();
canva_rel->Draw();*/




//==============================================|  GENERATED VS DETECTED  |===================================================

TCanvas* canvas_37 = new TCanvas("canvas37", "relation Photons generated vs detected for muons absorber 70cm", 1600, 1200);
TH2D *photons_37 = new TH2D("photons_37", "Generated photons vs Detected photons by Muons with absorber 60 cm thick ",500, 0.001, 220000, 500, 0.001, 5000); //<-- se cambió el origen del bin

photons_37->GetXaxis()->SetTitle("Generated photons");
photons_37->GetYaxis()->SetTitle("Detected photons");

photons_37->SetTitle("relation Photons generated vs detected muons absorber 70cm");

tree->Draw("Total_Photons_Detected:Total_Photons_Generated>>+photons_37","!(Total_Photons_Detected==0 && Total_Photons_Generated==0)", "COLZ");

canvas_37->SetGrid();
//h2photons->Draw("COLZ");
canvas_37->Update();
canvas_37->Draw();





//======================================  DISPERSSION ANGLE RESPECT TO AXIS Y  ======================================


// In layer B

TCanvas *canvas_38 = new TCanvas("canvas_38", "Histogram angle dispersion Abs 70 cm for layer B", 1600, 1200);
TH1D *graph_38 = new TH1D("dispersion_angle_B", "Angle dispersion in layer B", 93, 0, 6.2);

graph_38->SetLineColor(kSpring+2);
graph_38->SetFillColor(kSpring+2);
graph_38->SetFillStyle(3011);



for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (angle_b >= 0 ){
        graph_38->Fill(angle_b);  
   }   
}

graph_38->SetTitle("Dispersion angle by hits in with absorber 70 cm thick Muons in layer B");
graph_38->GetXaxis()->SetTitle("Degrees °");
graph_38->GetYaxis()->SetTitle("Entries");

graph_38->Draw("HIST");

canvas_38->SetGrid();
canvas_38->Update();


//IN layer A

TCanvas *canvas_39 = new TCanvas("canvas_37", "Histogram angle dispersion Abs 70 cm for layer A", 1600, 1200);
TH1D *graph_39 = new TH1D("dispersion_angle_B", "Angle dispersion in layer A", 92, 0, 6.2);

graph_39->SetLineColor(kAzure+7);
graph_39->SetFillColor(kAzure+7);
graph_39->SetFillStyle(3012);



for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (angle_a >= 0 ){
        graph_39->Fill(angle_a);  
   }   
}

graph_39->SetTitle("Dispersion angle by hits in with absorber 70 cm thick Muons in layer A");
graph_39->GetXaxis()->SetTitle("Degrees °");
graph_39->GetYaxis()->SetTitle("Entries");

graph_39->Draw("HIST");

canvas_39->SetGrid();
canvas_39->Update();



//================================================================|  HITS POSSITIONS AND ACEPTANCE  |==============================================
//plot 40

TCanvas *XZ = new TCanvas("position_x_z","Position XZ for muons in the Module", 1700, 1300);
    //XZ->SetGrid();

    TH2D *xza1 = new TH2D("xza1","Position XZ on Layers by muons with absorber",500,-60,60,500,-60,60 );
    TH2D *xzb1 = new TH2D("xzb1","Position XZ on Layers by muons with absorber",500,-60,60,500,-60,60 );

                                                                                    //  | put here: HIT_particle_passed_both_layers == 1
    tree->Draw("Position_z_Detected_On_Layer_A:Position_x_Detected_On_Layer_A>> xza1", "", "COLZ");
    tree->Draw("Position_z_Detected_On_Layer_B:Position_x_Detected_On_Layer_B>> xzb1", "", "COLZ");
    
    xza1->SetStats(0);
    xzb1->SetStats(0);

 
    xzb1->GetXaxis()->SetTitle("position X [cm]");
    xzb1->GetYaxis()->SetTitle("position Z [cm]");

    xzb1->Draw("COLZ");
    xza1->Draw("SAME COLZ");
    

    std::vector<TLine*> lines;
    std::vector<TLine*> hlines;

    Double_t x_start = -51.019;
    Double_t y_start = -51.019;
    Double_t x_end = x_start + 5.102 * 20;  // hasta la línea 21
    Double_t y_end = y_start + 5.102 * 20;  // hasta la línea 21
    
    Double_t y_min = -55; 
    Double_t y_max =  55;  

    Double_t x_min = -55;  
    Double_t x_max =  55;
    
    for (int i = 0; i < 21; ++i) {
        Double_t x = x_start + i * 5.102;
        TLine* line = new TLine(x, y_min, x, y_max);
        line->SetLineColor(kBlue+2);
        line->SetLineStyle(2);
        line->SetLineWidth(2);
        line->Draw("SAME");
        lines.push_back(line);  // guardarlas si quieres manipularlas luego
    }

    for (int i = 0; i < 21; ++i) {
        Double_t y = y_start + i * 5.102;
        TLine* hline = new TLine(x_min, y, x_max, y);
        hline->SetLineColor(kBlue+2);     // Color diferente a las verticales
        hline->SetLineStyle(2);           // Línea punteada
        hline->SetLineWidth(2);
        hline->Draw("SAME");
        hlines.push_back(hline);
    }




//================================================================|  ENERGY TO GET SIGMAS |===================================================

TCanvas *canvas_41 = new TCanvas("Energy_Deposition", "Histogram Total energy deposition ", 1600, 1200);
TH1D *graph_41= new TH1D("Total_energy_deposition", "Total energy deposition ", 92, 0,22);

graph_41->SetLineColor(kRed+1);
graph_41->SetFillColor(kRed);
graph_41->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_energy_deposition > 0 ){
   graph_41->Fill(total_energy_deposition);  
    }   
}
graph_41->SetTitle("Total energy deposition in module with absorber Muons");
graph_41->GetXaxis()->SetTitle("Energy [MeV]");
graph_41->GetYaxis()->SetTitle("Entries");

graph_41->Draw("HIST");


// Cálculo del promedio y desviación estándar
    double mean = graph_41->GetMean();
    double stddev = graph_41->GetStdDev();

    // Líneas verticales
    double yMax = graph_41->GetMaximum();
    TLine *line_mean = new TLine(mean, 0, mean, yMax);
    line_mean->SetLineColor(kBlue);
    line_mean->SetLineWidth(2);
    line_mean->SetLineStyle(2);
    line_mean->Draw("same");

    // 1 sigma
    TLine *line_m1 = new TLine(mean - stddev, 0, mean - stddev, yMax);
    TLine *line_p1 = new TLine(mean + stddev, 0, mean + stddev, yMax);
    line_m1->SetLineColor(kGreen+2);
    line_p1->SetLineColor(kGreen+2);
    line_m1->SetLineWidth(2);
    line_p1->SetLineWidth(2);
    line_m1->SetLineStyle(2);
    line_p1->SetLineStyle(2);
    line_m1->Draw("same");
    line_p1->Draw("same");

    // 2 sigma
    TLine *line_m2 = new TLine(mean - 2*stddev, 0, mean - 2*stddev, yMax);
    TLine *line_p2 = new TLine(mean + 2*stddev, 0, mean + 2*stddev, yMax);
    line_m2->SetLineColor(kOrange+7);
    line_p2->SetLineColor(kOrange+7);
    line_m2->SetLineWidth(2);
    line_p2->SetLineWidth(2);
    line_m2->SetLineStyle(2);
    line_p2->SetLineStyle(2);
    line_m2->Draw("same");
    line_p2->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries = graph_41->GetEntries();
    int entries_1sigma = graph_41->Integral(graph_41->FindBin(mean - stddev), graph_41->FindBin(mean + stddev));
    int entries_2sigma = graph_41->Integral(graph_41->FindBin(mean - 2*stddev), graph_41->FindBin(mean + 2*stddev));

    double perc_1sigma = 100.0 * entries_1sigma / totalEntries;
    double perc_2sigma = 100.0 * entries_2sigma / totalEntries;

    // Mostrar estadísticas
    TPaveText *pave = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave->SetFillColor(0);
    pave->SetBorderSize(1);
    pave->SetTextFont(42);
    pave->AddText(Form("Mean = %.3f MeV", mean));
    pave->AddText(Form("Sigma = %.3f MeV", stddev));
    pave->AddText(Form("2*Sigma = %.3f MeV", 2*stddev));
    pave->AddText(Form("%% in [Mean±1#sigma]: %.1f%%", perc_1sigma));
    pave->AddText(Form("%% in [Mean±2#sigma]: %.1f%%", perc_2sigma));
    pave->Draw();

    canvas_41->SetGrid();
    canvas_41->Update();


//======================================================== EFF WITH SIGMAS EDEP ============================================


vector<int> HitCounts_III(20, 0);
vector<int> momentumCounts_III(20, 0); 

std::vector<double> momentumEdges_III = {0.10, 0.22, 0.34, 0.46, 0.58, 0.7, 0.82, 0.94, 1.06, 1.18, 1.30, 1.42, 1.54, 1.66, 1.78, 1.9, 2.02, 2.14, 2.26, 2.38, 2.50};


vector<Double_t> edep_eff_0(20, 0); 
 vector<Double_t> edep_eff_1(20, 0);
 vector<Double_t> edep_eff_2(20, 0);

 for (Long64_t i = 0; i < nEntries; ++i) {

    tree->GetEntry(i);
    int momentumRange = -1;


    for (int j = 0; j < 20; ++j) {
        if (particleMomentum >= momentumEdges_III[j] && particleMomentum < momentumEdges_III[j+1]) {
            momentumRange = j;
            break;
            }
        }

        momentumCounts_III[momentumRange]++;

        if(Hit == 1){
        HitCounts_III[momentumRange]++; 
        }

        if(total_energy_deposition > 3.35 && total_energy_deposition < 3.85 ){
        //edep_eff_0[momentumRange]+= total_energy_deposition;
        edep_eff_0[momentumRange]++;
        } 

         if(total_energy_deposition > 2.687 && total_energy_deposition < 4.503 ){
        //edep_eff_1[momentumRange]+= total_energy_deposition;
        edep_eff_1[momentumRange]++;
        } 

        if(total_energy_deposition > 1.794 && total_energy_deposition < 5.406 ){
        //edep_eff_2[momentumRange]+= total_energy_deposition;
        edep_eff_2[momentumRange]++;
        } 

    }

vector<Double_t> yValues_E_eff_0;
vector<Double_t> yValues_E_eff_1;
vector<Double_t> yValues_E_eff_2;
vector<Double_t> xValues_III; 

cout << "\n"<< endl; 
cout << "EFICIENCIA CON ENERGÍA X"<< endl; 
cout << "\n"<< endl; 

for (int i = 0; i < 20; ++i) {

        Double_t momento = (i * 0.12) + 0.1 ;
        xValues_III.push_back(momento);

        double eff_e0 =  (edep_eff_0[i] / momentumCounts_III[i] ) * 100;
         if(eff_e0 >0){
        yValues_E_eff_0.push_back(eff_e0);
        }
        else {
            double zero = 0;
            yValues_E_eff_0.push_back(zero);
        }
        //yValues_E_eff_0.push_back(eff_e0);
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV - " << ((i + 1) * 0.12) + 0.1
             << " GeV):     " << edep_eff_0[i] << " energías ,   " << momentumCounts_III[i] << "  momentos en el rango . " 
             << "       Eficiencia:     " << eff_e0 << " %. " << endl; 
    }

cout << "\n"<< endl; 
cout << "EFICIENCIA CON ENERGÍA X ± SIGMA"<< endl;
cout << "\n"<< endl; 
for (int i = 0; i < 20; ++i) {
        double eff_e1 =  (edep_eff_1[i] / momentumCounts_III[i] ) * 100;
         if(eff_e1 >0){
        yValues_E_eff_1.push_back(eff_e1);
        }
        else {
            double zero = 0;
            yValues_E_eff_1.push_back(zero);
        }
        //yValues_E_eff_1.push_back(eff_e1);
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV - " << ((i + 1) * 0.12) + 0.1
             << " GeV):     " << edep_eff_1[i] << " energías ,   " << momentumCounts_III[i] << "  momentos en el rango . " 
             << "       Eficiencia:     " << eff_e1 << " %. " << endl; 
    }

cout << "\n"<< endl; 
cout << "EFICIENCIA CON ENERGÍA X ± 2 * SIGMA"<< endl;
cout << "\n"<< endl; 
for (int i = 0; i < 20; ++i) {
        double eff_e2 =  (edep_eff_2[i] / momentumCounts_III[i] ) * 100;
        if(eff_e2 >0){
        yValues_E_eff_2.push_back(eff_e2);
        }
        else {
            double zero = 0;
            yValues_E_eff_2.push_back(zero);
        }
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV - " << ((i + 1) * 0.12) + 0.1
             << " GeV):     " << edep_eff_2[i] << " energías ,   " << momentumCounts_III[i] << "  momentos en el rango . " 
             << "       Eficiencia:     " << eff_e2 << " %. " << endl; 
    }

cout << "\n"<< endl; 



    /*double_t xMin = min(*min_element(yValues_E_eff_0.begin(),yValues_E_eff_0.end()), *min_element(yValues_E_eff_2.begin(),yValues_E_eff_2.end()));
    double_t xMax = max(*max_element(yValues_E_eff_0.begin(), yValues_E_eff_0.end()), *max_element(yValues_E_eff_2.begin(),yValues_E_eff_2.end()));

    double_t yMin = min(*min_element(yValues_E_eff_0.begin(), yValues_E_eff_0.end()), *min_element(yValues_E_eff_2.begin(), yValues_E_eff_2.end()));
    double_t yMaX = max(*max_element(yValues_E_eff_0.begin(), yValues_E_eff_0.end()), *max_element(yValues_E_eff_2.begin(), yValues_E_eff_2.end()));

    xMin -= 0.1 * (xMax - xMin);
    xMax += 0.1 * (xMax - xMin);

    yMin -= 0.1 * (yMaX - yMin);
    yMaX += 0.1 * (yMaX - yMin);*/


TCanvas* canvas_42 = new TCanvas("canvas_42", "Efficiency with energy deposition and sigmas", 1600, 1200);
   TGraph* graph_42 = new TGraph(xValues_III.size(), &xValues_III[0], &yValues_E_eff_0[0]);
   TGraph* graph_43 = new TGraph(xValues_III.size(), &xValues_III[0], &yValues_E_eff_1[0]);
   TGraph* graph_44 = new TGraph(xValues_III.size(), &xValues_III[0], &yValues_E_eff_2[0]);
   
   graph_44->SetTitle("Efficiency with nergy deposition and Standar Deviation");

   graph_44->SetMarkerStyle(47);
   graph_44->SetMarkerColor(kGreen-3); 
   graph_44->SetMarkerSize(3.5);
   graph_44->GetXaxis()->SetTitle("Momentum [GeV/c]");
   //graph_44->GetXaxis()->SetLimits(xMin, xMax);
   graph_44->GetYaxis()->SetTitle("Efficiency [%]");
   //graph_44->GetYaxis()->SetLimits(yMin, yMax);
   graph_44->Draw("AP");


   graph_42->SetMarkerStyle(20);
   graph_42->SetMarkerColor(kRed); 
   graph_42->SetMarkerSize(3);
   graph_42->Draw("P SAME");

   graph_43->SetMarkerStyle(34);
   graph_43->SetMarkerColor(kAzure+7); 
   graph_43->SetMarkerSize(3);
   graph_43->Draw("P SAME");


   // Añadir leyenda
   TLegend* legend_42 = new TLegend(0.7, 0.7, 0.9, 0.9);
   legend_42->AddEntry(graph_42, "Energies in the average values", "lp");
   legend_42->AddEntry(graph_43, "avg ± 1 * simga", "lp");
   legend_42->AddEntry(graph_44, "avg ± 2 * simga", "lp");
   legend_42->Draw();

   canvas_42->SetGrid();
   canvas_42->Update();


}





