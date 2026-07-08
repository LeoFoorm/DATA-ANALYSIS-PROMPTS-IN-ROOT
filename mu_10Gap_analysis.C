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

void mu_10Gap_analysis()
{

 TFile *file = TFile::Open("mu_Abs70_Gap10_Angle_3F.root", "READ");

 TTree *tree = (TTree *)file->Get("Edep");
 TTree *tree2 = (TTree *)file->Get("Edep_2");

//--------------------------------------------------------------------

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

    
   Double_t p_t = 0.0;
   Double_t edep_abs = 0.0;
   
   Double_t total_edep_sec = 0.0;
   Double_t total_edep_sec_A = 0.0;
   Double_t total_edep_sec_B = 0.0;
   
   int total_det_pho = 0.0;
   Double_t total_det_pho_A = 0.0;
   Double_t total_det_pho_B = 0.0;
   
   Double_t total_gen_pho = 0.0;
   Double_t total_gen_pho_A = 0.0;
   Double_t total_gen_pho_B = 0.0;
   
   Double_t bar_id_sec_A = 0.0;
   Double_t bar_id_sec_B = 0.0;
   
    Double_t sec_coor_x_a = 0.0;
    Double_t sec_coor_z_a = 0.0;
    Double_t sec_coor_x_b = 0.0;
    Double_t sec_coor_z_b = 0.0;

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


    tree->SetBranchAddress("P_t", &p_t);
    tree->SetBranchAddress("Total_Energy_Deposit_Absorber", &edep_abs);
    tree->SetBranchAddress("total_edep_sec_aprticles", &total_edep_sec);
    tree->SetBranchAddress("Total_Edep_A_sec", &total_edep_sec_A);
    tree->SetBranchAddress("Total_Edep_B_sec", &total_edep_sec_B);
    tree->SetBranchAddress("Total_Photons_Detected_sec", &total_det_pho);
    tree->SetBranchAddress("Total_Detected_Photons_A_sec", &total_det_pho_A);
    tree->SetBranchAddress("Total_Detected_Photons_B_sec", &total_det_pho_B);   
    tree->SetBranchAddress("Total_Photons_Generated_sec", &total_gen_pho);
    tree->SetBranchAddress("Total_Generated_Photons_A_sec", &total_gen_pho_A);
    tree->SetBranchAddress("Total_Generated_Photons_B_sec", &total_gen_pho_B);
    
    tree2->SetBranchAddress("Copy_num_Bar_Traversed_A_s", &bar_id_sec_A);
    tree2->SetBranchAddress("Copy_num_Bar_Traversed_B_s", &bar_id_sec_B);
    tree2->SetBranchAddress("Position_x_Detected_On_Layer_A_s",  &sec_coor_x_a);
    tree2->SetBranchAddress("Position_z_Detected_On_Layer_A_s",  &sec_coor_z_a);
    tree2->SetBranchAddress("Position_x_Detected_On_Layer_B_s",  &sec_coor_x_b);
    tree2->SetBranchAddress("Position_z_Detected_On_Layer_B_s",  &sec_coor_z_b);


//===========================================
Long64_t nEntries = tree->GetEntries(); //===
//===========================================



// (1)                                              p_t VS Total Energy Loss (TH2D) 


TCanvas* canva_bethe_mu_si = new TCanvas("canva_2", "Transverse Momentum [GeV] vs Total Energy Deposition [MeV] Absorber 70 cm - Gap 10 cm - for Muons", 1600, 1200);
TH2D *edepmuon_abs = new TH2D("edepmuon_abs", "Muons Transverse Momentun [GeV] vs Total Deposited Energy [MeV] - Absorber 70 cm - Gap 10 cm - for Muons",250, 0.1, 2.5, 250, 0, 20);
tree->Draw("Total_Energy_Deposition:P_t>>edepmuon_abs", "Total_Energy_Deposition > 0","COLZ");

edepmuon_abs->SetTitle("Momento transverso de particulas [GeV/c] vs Energia total depositada en MID (ambas capas) [MeV] Absorber 70 cm - Gap 10 cm - 3 Fibras  Muones");
edepmuon_abs->GetXaxis()->SetTitle("Momento transverso de particulas [GeV/c]");
edepmuon_abs->GetYaxis()->SetTitle("Energia total depositada [MeV]");

canva_bethe_mu_si->SetGrid();
edepmuon_abs->Draw("COLZ");
canva_bethe_mu_si->Update();
canva_bethe_mu_si->Draw();
canva_bethe_mu_si->SaveAs("figures_gap_mu_prime/edep_pt_10gap_muones.png");

// (1.1) oooooooooooooooooooooooooooooooooooooooooooooooooo POR CAPA oooooooooooooooooooooooooooooooooooooooooooooooooo

 //                                   p_t VS  Energy Loss in layer B (TH2D) 


TCanvas* canva_bethe_mu_si_B = new TCanvas("canva_bethe_mu__B", "Transverse Momentum [GeV] vs Total Energy Deposition [MeV] with Absorber for Muons for layer B", 1600, 1200);
TH2D *edepmuon_abs_B = new TH2D("edepmuon_abs_B", "Muons Transverse Momentun [GeV] vs Total Deposited Energy [MeV] for Muons with absorber for layer B",250, 0.1, 2.5, 250, 0, 11);
tree->Draw("total_edep_on_B:P_t>>edepmuon_abs_B", "total_edep_on_B > 0","COLZ");

edepmuon_abs_B->SetTitle("Momento transverso de particulas [GeV/c] vs Energia total depositada en MID (B) [MeV] Absorber 70 cm - Gap 10 cm - 3 Fibras  Muones");
edepmuon_abs_B->GetXaxis()->SetTitle("Momento transverso de particulas [GeV/c]");
edepmuon_abs_B->GetYaxis()->SetTitle("Energia total depositada [MeV]");

canva_bethe_mu_si_B->SetGrid();
edepmuon_abs_B->Draw("COLZ");
canva_bethe_mu_si_B->Update();
canva_bethe_mu_si_B->Draw();
canva_bethe_mu_si_B->SaveAs("figures_gap_mu_prime/edep_B_pt_10gap_muones.png");

//oooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooo






// (2) ================================================  TOTAL HITS  ========================================================
TCanvas *Hit1 = new TCanvas("Hit1", "Hits on the module", 1600, 1200);
TH1D *hit1 = new TH1D("hit1", "Hits en el Modulo (ambas capas) Absorber - 70 cm - Gap 10 cm - 3 Fibras", 2, 0,2);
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
hit1->GetYaxis()->SetTitle("Entradas");

hit1->Draw("HIST");

Hit1->SetGrid();
Hit1->Update();
Hit1->SaveAs("figures_gap_mu_prime/hits_10gap_muones.png");


//================================================  EFFICIENCY with HITS  ========================================================


vector<int> momentumCounts(20, 0);                
vector<int> HitCounts(20, 0);

std::vector<double> momentumEdges = { 0.10, 0.22, 0.34, 0.46, 0.58, 0.7, 0.82, 0.94, 1.06, 1.18, 1.30, 1.42, 1.54, 1.66, 1.78, 1.9, 2.02, 2.14, 2.26, 2.38, 2.50};


for (Long64_t i = 0; i < nEntries; ++i) {

    tree->GetEntry(i);
    int momentumRange = -1;


     for (int j = 0; j < 20; ++j) {
        if (p_t >= momentumEdges[j] && p_t < momentumEdges[j+1]) {
            momentumRange = j;
            break;
            }
        }
        momentumCounts[momentumRange]++;
    

    if(Hit == 1){
        HitCounts[momentumRange]++;
    }
}
//===========================================
    vector<Double_t> xValues;           //===
//===========================================
    vector<Double_t> yValues;

    cout<< "\n MUONES CON ABSORBER \n" <<endl;
    cout << "Resultados: Hits por rango de momento.\n"<<endl;

    for (size_t i = 0; i < HitCounts.size(); ++i) {
        Double_t momento = (i * 0.12) + 0.1 ;
        xValues.push_back(momento);

        int HITS = HitCounts[i];
        double_t EFF = ( static_cast<Double_t>(HITS)  /  momentumCounts[i] ) * 100;
        yValues.push_back(EFF);

        cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
             << " GeV/c):     " << HitCounts[i] << " hits,        " << momentumCounts[i] << "  momentos  en el rango. " 
             << "       Eficiencia:     " << EFF << " %. " << endl;   
    }
cout << "\n"<< endl;


// (3) ......................................  EFFICIENCY PLOT  ...................................... 

    TCanvas* canvas_7 = new TCanvas("Efficiency_canvas_7", "Momento  VS energia with absorber", 1600, 1200);
    TGraph* SiAbs = new TGraph(xValues.size(), &xValues[0], &yValues[0]);
    SiAbs->SetTitle("Momento transverso vs Eficiencia por Hit (impacto en ambas capas) - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");
    SiAbs->SetMarkerStyle(20);
    SiAbs->SetMarkerColor(kRed); 
    SiAbs->SetMarkerSize(2);
    SiAbs->GetXaxis()->SetTitle("Momeno transverso [GeV/c]");
  
    SiAbs->GetYaxis()->SetTitle("Efficiencia [%]");

    SiAbs->Draw("AP");

    // Añadir leyenda
    TLegend* legend = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend->AddEntry(SiAbs, "Gap 10 cm", "lp");
    legend->Draw();

    canvas_7->SetGrid();
    canvas_7->Update();
    canvas_7->SaveAs("figures_gap_mu_prime/eff_hit_10gap_muones.png");



//================================================  MEAN ENERGY  ========================================================
 vector<Double_t> edep(20, 0); 
 vector<Double_t> edep_B(10, 0);

 for (Long64_t i = 0; i < nEntries; ++i) {

    tree->GetEntry(i);
    int momentumRange = -1;

    for (int j = 0; j < 20; ++j) {
        if (p_t >= momentumEdges[j] && p_t < momentumEdges[j+1]) {
            momentumRange = j;
            break;
            }
        }
        if(Hit == 1){
        edep[momentumRange]+= total_energy_deposition;
        }  
        edep_B[momentumRange] += total_edep_layer_B;
    }

vector<Double_t> yValues_mean_energy;
cout << "Promedio de energía por momento transverso: \n" << endl;

for (int i = 0; i < 20; ++i) {
        double avgEnergy = (HitCounts[i] > 0) ? edep[i] / HitCounts[i] : 0.0;
        yValues_mean_energy.push_back(avgEnergy);
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
             << " GeV/c):     " << HitCounts[i] << " hits,        " << edep[i] << "  suma de energia depositada. " 
             << "       Promedio:     " << avgEnergy << " MeV " << endl; 
    }
cout << "\n"<< endl; 



//------------------------------------------------------------------------------------------------------------------
cout << "(B) Promedio de energía por momento transverso : \n" << endl;
vector<Double_t> yValues_mean_energy_B;
for (int i = 0; i < 20; ++i) {
        double avgEnergy_B = (HitCounts[i] > 0) ? edep_B[i] / HitCounts[i] : 0.0;
        yValues_mean_energy_B.push_back(avgEnergy_B);
        
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV - " << ((i + 1) * 0.12) + 0.1
             << " GeV):     " << HitCounts[i] << " hits,        " << edep_B[i] << "  suma de energia depositada en B. " 
             << "       Promedio:     " << avgEnergy_B << " MeV " << endl; 
    }
cout << "\n"<< endl; 



// (4) ...................................|  MEAN ENERGY PLOTS  |...................................

TCanvas* canvas_8 = new TCanvas("average_edep_canvas_8", "Average Energy Loss vs Transverse Momentum for muons with absorber", 1600, 1200);
    TGraph* graph_8 = new TGraph(xValues.size(), &xValues[0], &yValues_mean_energy[0]);
    //TGraph* NoAbs = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
    graph_8->SetTitle("Momento transverso vs Energia depositada promedio - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");
    graph_8->SetMarkerStyle(22);
    graph_8->SetMarkerColor(kBlue-2); 
    graph_8->SetMarkerSize(2.5);
    graph_8->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
  
    graph_8->GetYaxis()->SetTitle("Energia depositada promedio [MeV]");

    graph_8->Draw("AP");

    // Añadir leyenda
    TLegend* legend_8 = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend_8->AddEntry(graph_8, "Gap: 10 cm", "lp");
    legend_8->Draw();

    canvas_8->SetGrid();
    canvas_8->Update();
    canvas_8->SaveAs("figures_gap_mu_prime/promedio_edep_pt_10gap_muones.png");



//(4.1) Capa B

TCanvas* canvas_10 = new TCanvas("average_edep_canvas_10", "Average Energy Loss vs Transverse Momentum for muons with absorber  in Layer B", 1600, 1200);
    TGraph* graph_10 = new TGraph(xValues.size(), &xValues[0], &yValues_mean_energy_B[0]);
    graph_10->SetTitle("Momento transverso vs Energia depositada promedio en B - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");
    graph_10->SetMarkerStyle(22);
    graph_10->SetMarkerColor(kViolet-6); 
    graph_10->SetMarkerSize(1.5);
    graph_10->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
  
    graph_10->GetYaxis()->SetTitle("Energia depositada promedio [MeV]");

    graph_10->Draw("AP");


    // Añadir leyenda
    TLegend* legend_10 = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend_10->AddEntry(graph_10, "Gap: 10 cm", "lp");

    legend_10->Draw();

    canvas_10->SetGrid();
    canvas_10->Update();
    canvas_10->SaveAs("figures_gap_mu_prime/promedio_edep_B_pt_10gap_muones.png");







// (5) ===================================================== TOTAL DETECTED PHOTONS  ======================================================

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
photons_detected->SetTitle("Fotones detectados por ambas capas - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");
photons_detected->GetXaxis()->SetTitle("Fotones");
photons_detected->GetYaxis()->SetTitle("Entradas");

photons_detected->Draw("HIST");

// Cálculo del promedio y desviación estándar
    double mean_det = photons_detected->GetMean();
    double stddev_det = photons_detected->GetStdDev();

    // Líneas verticales
    double yMax_det = photons_detected->GetMaximum();
    TLine *line_mean_det = new TLine(mean_det, 0, mean_det, yMax_det);
    line_mean_det->SetLineColor(kBlue);
    line_mean_det->SetLineWidth(2);
    line_mean_det->SetLineStyle(2);
    line_mean_det->Draw("same");

    // 1 sigma
    TLine *line_m1_det = new TLine(mean_det - stddev_det, 0, mean_det - stddev_det, yMax_det);
    TLine *line_p1_det = new TLine(mean_det + stddev_det, 0, mean_det + stddev_det, yMax_det);
    line_m1_det->SetLineColor(kGreen+2);
    line_p1_det->SetLineColor(kGreen+2);
    line_m1_det->SetLineWidth(2);
    line_p1_det->SetLineWidth(2);
    line_m1_det->SetLineStyle(2);
    line_p1_det->SetLineStyle(2);
    line_m1_det->Draw("same");
    line_p1_det->Draw("same");

    // 2 sigma
    TLine *line_m2_det = new TLine(mean_det - 2*stddev_det, 0, mean_det - 2*stddev_det, yMax_det);
    TLine *line_p2_det = new TLine(mean_det + 2*stddev_det, 0, mean_det + 2*stddev_det, yMax_det);
    line_m2_det->SetLineColor(kOrange+7);
    line_p2_det->SetLineColor(kOrange+7);
    line_m2_det->SetLineWidth(2);
    line_p2_det->SetLineWidth(2);
    line_m2_det->SetLineStyle(2);
    line_p2_det->SetLineStyle(2);
    line_m2_det->Draw("same");
    line_p2_det->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries_det = photons_detected->GetEntries();
    int entries_1sigma_det = photons_detected->Integral(photons_detected->FindBin(mean_det - stddev_det), photons_detected->FindBin(mean_det + stddev_det));
    int entries_2sigma_det = photons_detected->Integral(photons_detected->FindBin(mean_det - 2*stddev_det), photons_detected->FindBin(mean_det + 2*stddev_det));

    double perc_1sigma_det = 100.0 * entries_1sigma_det / totalEntries_det;
    double perc_2sigma_det = 100.0 * entries_2sigma_det / totalEntries_det;

    // Mostrar estadísticas
    TPaveText *pave_det = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave_det->SetFillColor(0);
    pave_det->SetBorderSize(1);
    pave_det->SetTextFont(42);
    pave_det->AddText(Form("Mean = %.3f Fotones", mean_det));
    pave_det->AddText(Form("Sigma = %.3f Fotones", stddev_det));
    pave_det->AddText(Form("2*Sigma = %.3f Fotones", 2*stddev_det));
    pave_det->AddText(Form("%% in [Mean±1#sigma]: %.1f%%", perc_1sigma_det));
    pave_det->AddText(Form("%% in [Mean±2#sigma]: %.1f%%", perc_2sigma_det));
    pave_det->Draw();

canvas_11->SetGrid();
canvas_11->Update();
canvas_11->SaveAs("figures_gap_mu_prime/fotones_detectados_10gap_muones.png");



// (5.1) Capa B

TCanvas *canvas_15 = new TCanvas("canvas_15", "Histogram Total Detected Photons for Muons with absorber in layer B", 1600, 1200);
TH1D *photons_detected_B = new TH1D("Total_detected_photons_B", "Total detected photons for muons with absorber in layer B", 92, 0,3200);

photons_detected_B->SetLineColor(kOrange+7);
photons_detected_B->SetFillColor(kOrange+7);
photons_detected_B->SetFillStyle(3009);



for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_detected_photons_layer_B > 0 ){
    photons_detected_B->Fill(total_detected_photons_layer_B);  
    }   
}

photons_detected_B->SetTitle("Fotones detectados capa B - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");
photons_detected_B->GetXaxis()->SetTitle("Fotones");
photons_detected_B->GetYaxis()->SetTitle("Entradas");

photons_detected_B->Draw("HIST");

// Cálculo del promedio y desviación estándar
    double mean_det_B = photons_detected_B->GetMean();
    double stddev_det_B = photons_detected_B->GetStdDev();

    // Líneas verticales
    double yMax_det_B = photons_detected_B->GetMaximum();

    TLine *line_mean_det_B = new TLine(mean_det_B, 0, mean_det_B, yMax_det_B);
    line_mean_det_B->SetLineColor(kBlue);
    line_mean_det_B->SetLineWidth(2);
    line_mean_det_B->SetLineStyle(2);
    line_mean_det_B->Draw("same");

    // 1 sigma
    TLine *line_m1_det_B = new TLine(mean_det_B - stddev_det_B, 0, mean_det_B - stddev_det_B, yMax_det_B);
    TLine *line_p1_det_B = new TLine(mean_det_B + stddev_det_B, 0, mean_det_B + stddev_det_B, yMax_det_B);
    line_m1_det_B->SetLineColor(kGreen+2);
    line_p1_det_B->SetLineColor(kGreen+2);
    line_m1_det_B->SetLineWidth(2);
    line_p1_det_B->SetLineWidth(2);
    line_m1_det_B->SetLineStyle(2);
    line_p1_det_B->SetLineStyle(2);
    line_m1_det_B->Draw("same");
    line_p1_det_B->Draw("same");

    // 2 sigma
    TLine *line_m2_det_B = new TLine(mean_det_B - 2*stddev_det_B, 0, mean_det_B - 2*stddev_det_B, yMax_det_B);
    TLine *line_p2_det_B = new TLine(mean_det_B + 2*stddev_det_B, 0, mean_det_B + 2*stddev_det_B, yMax_det_B);
    line_m2_det_B->SetLineColor(kOrange+7);
    line_p2_det_B->SetLineColor(kOrange+7);
    line_m2_det_B->SetLineWidth(2);
    line_p2_det_B->SetLineWidth(2);
    line_m2_det_B->SetLineStyle(2);
    line_p2_det_B->SetLineStyle(2);
    line_m2_det_B->Draw("same");
    line_p2_det_B->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries_det_B = photons_detected_B->GetEntries();
    int entries_1sigma_det_B = photons_detected_B->Integral(photons_detected_B->FindBin(mean_det_B - stddev_det_B), photons_detected_B->FindBin(mean_det_B + stddev_det_B));
    int entries_2sigma_det_B = photons_detected_B->Integral(photons_detected_B->FindBin(mean_det_B - 2*stddev_det_B), photons_detected_B->FindBin(mean_det_B + 2*stddev_det_B));

    double perc_1sigma_det_B = 100.0 * entries_1sigma_det_B / totalEntries_det_B;
    double perc_2sigma_det_B = 100.0 * entries_2sigma_det_B / totalEntries_det_B;

    // Mostrar estadísticas
    TPaveText *pave_det_B = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave_det_B->SetFillColor(0);
    pave_det_B->SetBorderSize(1);
    pave_det_B->SetTextFont(42);
    pave_det_B->AddText(Form("Mean = %.3f Fotones", mean_det_B));
    pave_det_B->AddText(Form("Sigma = %.3f Fotones", stddev_det_B));
    pave_det_B->AddText(Form("2*Sigma = %.3f Fotones", 2*stddev_det_B));
    pave_det_B->AddText(Form("%% in [Mean±1#sigma]: %.1f%%", perc_1sigma_det_B));
    pave_det_B->AddText(Form("%% in [Mean±2#sigma]: %.1f%%", perc_2sigma_det_B));
    pave_det_B->Draw();


canvas_15->SetGrid();
canvas_15->Update();
canvas_15->SaveAs("figures_gap_mu_prime/fotones_detectados_B_10gap_muones.png");









// (6) ================================ TOTAL GENERATED PHOTONS ================================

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

photons_generated->SetTitle("Fotones generados por ambas capas - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");
photons_generated->GetXaxis()->SetTitle("Fotones");
photons_generated->GetYaxis()->SetTitle("Entradas");

photons_generated->Draw("HIST");


// Cálculo del promedio y desviación estándar
    double mean_gen = photons_generated->GetMean();
    double stddev_gen = photons_generated->GetStdDev();

    // Líneas verticales
    double yMax_gen = photons_generated->GetMaximum();
    TLine *line_mean_gen = new TLine(mean_gen, 0, mean_gen, yMax_gen);
    line_mean_gen->SetLineColor(kBlue);
    line_mean_gen->SetLineWidth(2);
    line_mean_gen->SetLineStyle(2);
    line_mean_gen->Draw("same");

    // 1 sigma
    TLine *line_m1_gen = new TLine(mean_gen - stddev_gen, 0, mean_gen - stddev_gen, yMax_gen);
    TLine *line_p1_gen = new TLine(mean_gen + stddev_gen, 0, mean_gen + stddev_gen, yMax_gen);
    line_m1_gen->SetLineColor(kGreen+2);
    line_p1_gen->SetLineColor(kGreen+2);
    line_m1_gen->SetLineWidth(2);
    line_p1_gen->SetLineWidth(2);
    line_m1_gen->SetLineStyle(2);
    line_p1_gen->SetLineStyle(2);
    line_m1_gen->Draw("same");
    line_p1_gen->Draw("same");

    // 2 sigma
    TLine *line_m2_gen = new TLine(mean_gen - 2*stddev_gen, 0, mean_gen - 2*stddev_gen, yMax_gen);
    TLine *line_p2_gen = new TLine(mean_gen + 2*stddev_gen, 0, mean_gen + 2*stddev_gen, yMax_gen);
    line_m2_gen->SetLineColor(kOrange+7);
    line_p2_gen->SetLineColor(kOrange+7);
    line_m2_gen->SetLineWidth(2);
    line_p2_gen->SetLineWidth(2);
    line_m2_gen->SetLineStyle(2);
    line_p2_gen->SetLineStyle(2);
    line_m2_gen->Draw("same");
    line_p2_gen->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries_gen = photons_generated->GetEntries();
    int entries_1sigma_gen = photons_generated->Integral(photons_generated->FindBin(mean_gen - stddev_gen), photons_generated->FindBin(mean_gen + stddev_gen));
    int entries_2sigma_gen = photons_generated->Integral(photons_generated->FindBin(mean_gen - 2*stddev_gen), photons_generated->FindBin(mean_gen + 2*stddev_gen));

    double perc_1sigma_gen = 100.0 * entries_1sigma_gen / totalEntries_gen;
    double perc_2sigma_gen = 100.0 * entries_2sigma_gen / totalEntries_gen;

    // Mostrar estadísticas
    TPaveText *pave_gen = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave_gen->SetFillColor(0);
    pave_gen->SetBorderSize(1);
    pave_gen->SetTextFont(42);
    pave_gen->AddText(Form("Mean = %.3f Fotones", mean_gen));
    pave_gen->AddText(Form("Sigma = %.3f Fotones", stddev_gen));
    pave_gen->AddText(Form("2*Sigma = %.3f Fotones", 2*stddev_gen));
    pave_gen->AddText(Form("%% in [Mean±1#sigma]: %.1f%%", perc_1sigma_gen));
    pave_gen->AddText(Form("%% in [Mean±2#sigma]: %.1f%%", perc_2sigma_gen));
    pave_gen->Draw();


canvas_12->SetGrid();
canvas_12->Update();
canvas_12->SaveAs("figures_gap_mu_prime/fotones_generados_10gap_muones.png");




// (6.1) Capa B
TCanvas *canvas_16 = new TCanvas("canvas_16", "Histogram Generated Photons Absorber 70 cm muons in layer B", 1600, 1200);
TH1D *photons_generated_B = new TH1D("Total_generated_photons_B", "Generated photons in layer B for muons", 91, 0, 160000);

photons_generated_B->SetLineColor(kAzure-5);
photons_generated_B->SetFillColor(kAzure-5);
photons_generated_B->SetFillStyle(3010);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_generated_photons_layer_B > 0 ){
    photons_generated_B->Fill(total_generated_photons_layer_B);  
    }   
}


photons_generated_B->SetTitle("Fotones generados capa B - Absorbedor 70 cm - GAp 10 cm - 3 Fibras Muones");
photons_generated_B->GetXaxis()->SetTitle("Fotones");
photons_generated_B->GetYaxis()->SetTitle("Entradas");

photons_generated_B->Draw("HIST");

// Cálculo del promedio y desviación estándar
    double mean_gen_B = photons_generated_B->GetMean();
    double stddev_gen_B = photons_generated_B->GetStdDev();

    // Líneas verticales
    double yMax_gen_B = photons_generated_B->GetMaximum();

    TLine *line_mean_gen_B = new TLine(mean_gen_B, 0, mean_gen_B, yMax_gen_B);
    line_mean_gen_B->SetLineColor(kBlue);
    line_mean_gen_B->SetLineWidth(2);
    line_mean_gen_B->SetLineStyle(2);
    line_mean_gen_B->Draw("same");

    // 1 sigma
    TLine *line_m1_gen_B = new TLine(mean_gen_B - stddev_gen_B, 0, mean_gen_B - stddev_gen_B, yMax_gen_B);
    TLine *line_p1_gen_B = new TLine(mean_gen_B + stddev_gen_B, 0, mean_gen_B + stddev_gen_B, yMax_gen_B);
    line_m1_gen_B->SetLineColor(kGreen+2);
    line_p1_gen_B->SetLineColor(kGreen+2);
    line_m1_gen_B->SetLineWidth(2);
    line_p1_gen_B->SetLineWidth(2);
    line_m1_gen_B->SetLineStyle(2);
    line_p1_gen_B->SetLineStyle(2);
    line_m1_gen_B->Draw("same");
    line_p1_gen_B->Draw("same");

    // 2 sigma
    TLine *line_m2_gen_B = new TLine(mean_gen_B - 2*stddev_gen_B, 0, mean_gen_B - 2*stddev_gen_B, yMax_gen_B);
    TLine *line_p2_gen_B = new TLine(mean_gen_B + 2*stddev_gen_B, 0, mean_gen_B + 2*stddev_gen_B, yMax_gen_B);
    line_m2_gen_B->SetLineColor(kOrange+7);
    line_p2_gen_B->SetLineColor(kOrange+7);
    line_m2_gen_B->SetLineWidth(2);
    line_p2_gen_B->SetLineWidth(2);
    line_m2_gen_B->SetLineStyle(2);
    line_p2_gen_B->SetLineStyle(2);
    line_m2_gen_B->Draw("same");
    line_p2_gen_B->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries_gen_B = photons_generated_B->GetEntries();
    int entries_1sigma_gen_B = photons_generated_B->Integral(photons_generated_B->FindBin(mean_gen_B - stddev_gen_B), photons_generated_B->FindBin(mean_gen_B + stddev_gen_B));
    int entries_2sigma_gen_B = photons_generated_B->Integral(photons_generated_B->FindBin(mean_gen_B - 2*stddev_gen_B), photons_generated_B->FindBin(mean_gen_B + 2*stddev_gen_B));

    double perc_1sigma_gen_B = 100.0 * entries_1sigma_gen_B / totalEntries_gen_B;
    double perc_2sigma_gen_B = 100.0 * entries_2sigma_gen_B / totalEntries_gen_B;

    // Mostrar estadísticas
    TPaveText *pave_gen_B = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave_gen_B->SetFillColor(0);
    pave_gen_B->SetBorderSize(1);
    pave_gen_B->SetTextFont(42);
    pave_gen_B->AddText(Form("Mean = %.3f Fotones", mean_gen_B));
    pave_gen_B->AddText(Form("Sigma = %.3f Fotones", stddev_gen_B));
    pave_gen_B->AddText(Form("2*Sigma = %.3f Fotones", 2*stddev_gen_B));
    pave_gen_B->AddText(Form("%% in [Mean±1#sigma]: %.1f%%", perc_1sigma_gen_B));
    pave_gen_B->AddText(Form("%% in [Mean±2#sigma]: %.1f%%", perc_2sigma_gen_B));
    pave_gen_B->Draw();

canvas_16->SetGrid();
canvas_16->Update();
canvas_16->SaveAs("figures_gap_mu_prime/fotones_generados_B_20gap_muones.png");










// (7)                                             TOTAL detected photons vs momentun (TH2D) 


TCanvas* canvas_18 = new TCanvas("canva_18", "Total detected photons  vs Momentum [GeV/c] with Absorber for Muons", 1600, 1200);
TH2D *graph_18 = new TH2D("graph_18", "Total detected photons  vs Momentum [GeV/c] with Absorber for Muons",400, 0.1, 2.5, 400, 0, 5000);
tree->Draw("Total_Photons_Detected:P_t>>graph_18", "Total_Photons_Detected > 0","COLZ");

graph_18->SetTitle("Momento transverso [GeV/c] vs Fotones detectados - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");
graph_18->GetXaxis()->SetTitle("Momento Transverso [GeV/c]");
graph_18->GetYaxis()->SetTitle("Fotones detectados");

canvas_18->SetGrid();
graph_18->Draw("COLZ");
canvas_18->Update();
canvas_18->Draw();
canvas_18->SaveAs("figures_gap_mu_prime/fotones_detectados_pt_10gap_muones.png");



// (7.1) Capa B
TCanvas* canvas_26 = new TCanvas("canvas_26", "Total detected photons vs Momentum [GeV/c] with Absorber for Muons in Layer B", 1600, 1200);
TH2D *graph_26 = new TH2D("graph_26", "Total detected photons vs Momentum [GeV/c] with Absorber for Muons in layer B",600, 0.1, 2.5, 600, 0, 2500);
tree->Draw("Total_Detected_Photons_B:P_t>>graph_26", "Total_Detected_Photons_B > 0","COLZ");

graph_26->SetTitle("Momento transverso [GeV/c] vs Fotones detectados capa B - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");
graph_26->GetXaxis()->SetTitle("Momento Transverso [GeV/c]");
graph_26->GetYaxis()->SetTitle("Fotones detectados");

canvas_26->SetGrid();
graph_26->Draw("COLZ");
canvas_26->Update();
canvas_26->Draw();
canvas_26->SaveAs("figures_gap_mu_prime/fotones_detectados_B_pt_10gap_muones.png");











// (8)                                             TOTAL generated photons vs momentun (TH2D) 


TCanvas* canvas_20 = new TCanvas("canvas_20", "Total generated photons vs Momentum [GeV/c] with Absorber for Muons", 1600, 1200);
TH2D *graph_20 = new TH2D("graph_20", "Total generated photons vs Momentum [GeV/c] with Absorber for Muons",400, 0.1, 2.5, 400, 0, 220000);
tree->Draw("Total_Photons_Generated:P_t>>graph_20", "Total_Photons_Generated > 0","COLZ");

graph_20->SetTitle("Momento transverso [GeV/c] vs Fotones generados - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");
graph_20->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
graph_20->GetYaxis()->SetTitle("Fotones generados");

canvas_20->SetGrid();
graph_20->Draw("COLZ");
canvas_20->Update();
canvas_20->Draw();

canvas_20->SaveAs("figures_gap_mu_prime/fotones_generados_pt_10gap_muones.png");



// (8.1) Capa B

TCanvas* canvas_28 = new TCanvas("canvas_28", "Total generated photons vs Momentum [GeV/c] with Absorber for Muons in Layer B", 1600, 1200);
TH2D *graph_28 = new TH2D("graph_28", "Total generated photons vs Momentum [GeV/c] with Absorber for Muons in layer B",600, 0.1, 2.5, 600, 0, 100000);
tree->Draw("Total_Generated_Photons_B:P_t>>graph_28", "Total_Generated_Photons_B > 0","COLZ");

graph_28->SetTitle("Momento transverso [GeV/c] vs Fotones generados capa B - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");
graph_28->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
graph_28->GetYaxis()->SetTitle("Fotones generados");

canvas_28->SetGrid();
graph_28->Draw("COLZ");
canvas_28->Update();
canvas_28->Draw();
canvas_28->SaveAs("figures_gap_mu_prime/fotones_generados_B_pt_10gap_munes.png");






//================================================  AVERAGE DETECTED & GENERATED PHOTONS  ========================================================
vector<Double_t> total_detected(20, 0); 
vector<Double_t> total_detected_B(20, 0);

vector<Double_t> total_generated(20, 0); 
vector<Double_t> total_generated_B(20, 0);

vector<int> HitCounts_II(20, 0);

std::vector<double> momentumEdges_II = {0.10, 0.22, 0.34, 0.46, 0.58, 0.7, 0.82, 0.94, 1.06, 1.18, 1.30, 1.42, 1.54, 1.66, 1.78, 1.9, 2.02, 2.14, 2.26, 2.38, 2.50};


for (Long64_t i = 0; i < nEntries; ++i) {

   tree->GetEntry(i);
   int momentumRange = -1;

   for (int j = 0; j < 20; ++j) {
       if (p_t >= momentumEdges_II[j] && p_t < momentumEdges_II[j+1]) {
           momentumRange = j;
           break;
           }

       }
       if(Hit == 1){
        HitCounts_II[momentumRange]++;
       total_detected[momentumRange]+= total_detected_gammas;
       total_generated[momentumRange]+= total_generated_gammas;
       }  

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
        
        cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
            << " GeV/c):     " << HitCounts_II[i] << " hits,        " << total_detected[i] << "  suma de fotones detectados. " 
            << "       Promedio:     " << avgDetec << " fotones detectados " << endl; 
   }
cout << "\n"<< endl; 


for (int i = 0; i < 20; ++i) {

       double avgGener = (HitCounts_II[i] > 0) ? total_generated[i] / HitCounts_II[i] : 0.0;
       yValues_avg_generated.push_back(avgGener);
        
        cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
            << " GeV/c):     " << HitCounts_II[i] << " hits,        " << total_generated[i] << "  suma de fotones generados. " 
            << "       Promedio:     " << avgGener << " fotones generados" << endl; 
   }
cout << "\n"<< endl; 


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


cout << "\n"<< endl; 



// ...................................|  AVERAGE DETECTED / GENERATED PHOTONS [ PLOTS ] |...................................


// (9) Average total detected

TCanvas* canvas_29 = new TCanvas("canvas_29", "Average total detected photons vs Transverse Momentum for muons with absorber", 1600, 1200);
   TGraph* graph_29 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_avg_detected[0]);
   graph_29->SetTitle("Momento transverso vs Promedio de fotones detectados - Absorbedor 70 cm - Gap 10 cm - 3 Firbas Muones");
   graph_29->SetMarkerStyle(22);
   graph_29->SetMarkerColor(kTeal+9); 
   graph_29->SetMarkerSize(3);
   graph_29->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
 
   graph_29->GetYaxis()->SetTitle("Promedio fotones detectados");

   graph_29->Draw("AP");

   // Añadir leyenda
   TLegend* legend_29 = new TLegend(0.7, 0.7, 0.9, 0.9);
   legend_29->AddEntry(graph_29, "Gap: 10 cm", "lp");
   legend_29->Draw();

   canvas_29->SetGrid();
   canvas_29->Update();
   canvas_29->SaveAs("figures_gap_mu_prime/promedio_fotones_detectados_pt_10gap_muones.png");



// (9.1) Capa B 
TCanvas* canvas_33 = new TCanvas("canvas_33", "Average detected photons vs Transverse Momentum for muons with absorber in Layer B", 1600, 1200);
TGraph* graph_33 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_avg_detected_B[0]);

graph_33->SetTitle("Momento transverso vs Promedio de fotones detectados capa B - Absorbedor 70 cm - Gap 10 cm - 3 Firbas Muones");
graph_33->SetMarkerStyle(33);
graph_33->SetMarkerColor(kMagenta+2); 
graph_33->SetMarkerSize(1.5);
graph_33->GetXaxis()->SetTitle("Momento transverso [GeV/c]");

graph_33->GetYaxis()->SetTitle("Promedio fotones detectados en B");

graph_33->Draw("AP");



TLegend* legend_33 = new TLegend(0.7, 0.7, 0.9, 0.9);
legend_33->AddEntry(graph_33, "Gap: 10 cm", "lp");
legend_33->Draw();

canvas_33->SetGrid();
canvas_33->Update();
canvas_33->SaveAs("figures_gap_mu_prime/promedio_fotones_detectados_B_pt_10gap_muones.png");










// (10) Average total generated

TCanvas* canvas_30 = new TCanvas("canvas_30", "Average total generated photons vs Transverse Momentum for muons with absorber", 1600, 1200);
   TGraph* graph_30 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_avg_generated[0]);
   graph_30->SetTitle("Momento transverso vs Promedio de fotones generados - Absorbedor 70 cm - Gap 10 cm - 3 Firbas Muones");
   graph_30->SetMarkerStyle(23);
   graph_30->SetMarkerColor(kGreen-7); 
   graph_30->SetMarkerSize(3);
   graph_30->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
 
   graph_30->GetYaxis()->SetTitle("Fotones generados promedio");

   graph_30->Draw("AP");


   // Añadir leyenda
   TLegend* legend_30 = new TLegend(0.7, 0.7, 0.9, 0.9);
   legend_30->AddEntry(graph_30, "Gap: 10 cm", "lp");
   legend_30->Draw();

   canvas_30->SetGrid();
   canvas_30->Update();
   canvas_30->SaveAs("figures_gap_mu_prime/promedio_fotones_generados_pt_10gap_muones.png");




// (10.1) Capa B
TCanvas* canvas_34 = new TCanvas("canvas_34", "Average generated photons vs Transverse Momentum for muons with absorber in Layer B", 1600, 1200);
TGraph* graph_34 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_avg_generated_B[0]);

graph_34->SetTitle("Momento transverso vs Promedio de fotones generados capa B- Absorbedor 70 cm - Gap 10 cm - 3 Firbas Muones");
graph_34->SetMarkerStyle(47);
graph_34->SetMarkerColor(kViolet+8); 
graph_34->SetMarkerSize(1.5);
graph_34->GetXaxis()->SetTitle("Momento transverso [GeV/c]");

graph_34->GetYaxis()->SetTitle("Fotones generados promedio en B");

graph_34->Draw("AP");


TLegend* legend_34 = new TLegend(0.7, 0.7, 0.9, 0.9);
legend_34->AddEntry(graph_34, "Gap: 10 cm", "lp");
legend_34->Draw();

canvas_34->SetGrid();
canvas_34->Update();
canvas_34->SaveAs("figures_gap_mu_prime/promedio_fotones_generados_B_pt_10gap_muones.png");












// (11) =============================================| EFICIENCIA DE DETECCIÓN DE FOTONES |=============================================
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
photons_2->SetTitle("Momento transverso vs Eficiencia de deteccion de fotones - Absorbedor 70 cm - Gap 10 cm - 3 Firbas Muones");
photons_2->SetMarkerStyle(20);    
photons_2->SetMarkerSize(2);      
photons_2->SetMarkerColor(kTeal+2);
photons_2->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
photons_2->GetYaxis()->SetTitle("Efficiencia de deteccion de fotones [%]");

photons_2->Draw("AP");

canvas_36->SetGrid();
canvas_36->Update();



//  ======================================  DISPERSSION ANGLE RESPECT TO AXIS Y  ======================================




// (12) ================================================================|  HITS POSSITIONS AND ACEPTANCE  |==============================================


TCanvas *XZ = new TCanvas("position_x_z","Position XZ for muons in the Module", 1700, 1300);


    TH2D *xza1 = new TH2D("xza1","Posiciones XZ de impacto en ambas capas - Abosrbedor 70 cm - Gap 10 cm - 3 Fibras Muones",500,-60,60,500,-60,60 );
    TH2D *xzb1 = new TH2D("xzb1","Posiciones XZ de impacto en ambas capas - Abosrbedor 70 cm - Gap 10 cm - 3 Fibras Muones ",500,-60,60,500,-60,60 );

                                                                                    //  | put here: HIT_particle_passed_both_layers == 1
    tree->Draw("Position_z_Detected_On_Layer_A:Position_x_Detected_On_Layer_A>> xza1", "HIT_particle_passed_both_layers == 1", "COLZ");
    tree->Draw("Position_z_Detected_On_Layer_B:Position_x_Detected_On_Layer_B>> xzb1", "HIT_particle_passed_both_layers == 1", "COLZ");
    
    xza1->SetStats(0);
    xzb1->SetStats(0);

 
    xzb1->GetXaxis()->SetTitle("Posición X [cm]");
    xzb1->GetYaxis()->SetTitle("Posición Z [cm]");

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

    XZ->Update();
    XZ->SaveAs("figures_gap_mu_prime/impactos_10gap_muones.png");




// (13) ================================================================|  ENERGY TO GET SIGMAS |===================================================

TCanvas *canvas_41 = new TCanvas("Energy_Deposition", "Histogram Total energy deposition ", 1600, 1200);
TH1D *graph_41= new TH1D("Total_energy_deposition", "Total energy deposition ", 92, 0, 20.5);

graph_41->SetLineColor(kRed+1);
graph_41->SetFillColor(kRed);
graph_41->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_energy_deposition > 0 ){
   graph_41->Fill(total_energy_deposition);  
    }   
}
graph_41->SetTitle("Energia total depositada en el modulo - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");
graph_41->GetXaxis()->SetTitle("Energia [MeV]");
graph_41->GetYaxis()->SetTitle("Entradas");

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
    pave->AddText(Form("Promedio = %.3f MeV", mean));
    pave->AddText(Form("Sigma = %.3f MeV", stddev));
    pave->AddText(Form("2*Sigma = %.3f MeV", 2*stddev));
    pave->AddText(Form("%% in [Promedio±1#sigma]: %.1f%%", perc_1sigma));
    pave->AddText(Form("%% in [Promedio±2#sigma]: %.1f%%", perc_2sigma));
    pave->Draw();

    canvas_41->SetGrid();
    canvas_41->Update();
    canvas_41->SaveAs("figures_gap_mu_prime/edep_10gap_muones.png");




// (13.1) Capa B

TCanvas *canvas_eB = new TCanvas("Energy_Deposition_B", "Histogram Total energy deposition in B ", 1600, 1200);
TH1D *graph_eB= new TH1D("Total_energy_deposition_B", "Total energy deposition in B", 92, 0, 15);

graph_eB->SetLineColor(kRed+1);
graph_eB->SetFillColor(kRed);
graph_eB->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_edep_layer_B > 0 ){
   graph_eB->Fill(total_edep_layer_B);  
    }   
}
graph_eB->SetTitle("Energia total depositada en Capa B - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");
graph_eB->GetXaxis()->SetTitle("Energia [MeV]");
graph_eB->GetYaxis()->SetTitle("Entradas");

graph_eB->Draw("HIST");


// Cálculo del promedio y desviación estándar
    double mean_B = graph_eB->GetMean();
    double stddev_B = graph_eB->GetStdDev();

    // Líneas verticales
    double yMax_B = graph_eB->GetMaximum();
    TLine *line_mean_B = new TLine(mean_B, 0, mean_B, yMax_B);
    line_mean_B->SetLineColor(kBlue);
    line_mean_B->SetLineWidth(2);
    line_mean_B->SetLineStyle(2);
    line_mean_B->Draw("same");

    // 1 sigma
    TLine *line_m1_B = new TLine(mean_B - stddev_B, 0, mean_B - stddev_B, yMax_B);
    TLine *line_p1_B = new TLine(mean_B + stddev_B, 0, mean_B + stddev_B, yMax_B);
    line_m1_B->SetLineColor(kGreen+2);
    line_p1_B->SetLineColor(kGreen+2);
    line_m1_B->SetLineWidth(2);
    line_p1_B->SetLineWidth(2);
    line_m1_B->SetLineStyle(2);
    line_p1_B->SetLineStyle(2);
    line_m1_B->Draw("same");
    line_p1_B->Draw("same");

    // 2 sigma
    TLine *line_m2_B = new TLine(mean_B - 2*stddev_B, 0, mean_B - 2*stddev_B, yMax_B);
    TLine *line_p2_B = new TLine(mean_B + 2*stddev_B, 0, mean_B + 2*stddev_B, yMax_B);
    line_m2_B->SetLineColor(kOrange+7);
    line_p2_B->SetLineColor(kOrange+7);
    line_m2_B->SetLineWidth(2);
    line_p2_B->SetLineWidth(2);
    line_m2_B->SetLineStyle(2);
    line_p2_B->SetLineStyle(2);
    line_m2_B->Draw("same");
    line_p2_B->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries_B = graph_eB->GetEntries();
    int entries_1sigma_B = graph_eB->Integral(graph_eB->FindBin(mean_B - stddev_B), graph_eB->FindBin(mean_B + stddev_B));
    int entries_2sigma_B = graph_eB->Integral(graph_eB->FindBin(mean_B - 2*stddev_B), graph_eB->FindBin(mean_B + 2*stddev_B));

    double perc_1sigma_B = 100.0 * entries_1sigma_B / totalEntries_B;
    double perc_2sigma_B = 100.0 * entries_2sigma_B / totalEntries_B;

    // Mostrar estadísticas
    TPaveText *pave_B = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave_B->SetFillColor(0);
    pave_B->SetBorderSize(1);
    pave_B->SetTextFont(42);
    pave_B->AddText(Form("Promedio = %.3f MeV", mean_B));
    pave_B->AddText(Form("Sigma = %.3f MeV", stddev_B));
    pave_B->AddText(Form("2*Sigma = %.3f MeV", 2*stddev_B));
    pave_B->AddText(Form("%% in [Promedio±1#sigma]: %.1f%%", perc_1sigma_B));
    pave_B->AddText(Form("%% in [Promedio±2#sigma]: %.1f%%", perc_2sigma_B));
    pave_B->Draw();

    canvas_eB->SetGrid();
    canvas_eB->Update();
    canvas_eB->SaveAs("figures_gap_mu_prime/edep_B_10gap_muones.png");








// (14) ======================================================== EFF WITH SIGMAS EDEP ============================================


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
        if (p_t >= momentumEdges_III[j] && p_t < momentumEdges_III[j+1]) {
            momentumRange = j;
            break;
            }
        }

    momentumCounts_III[momentumRange]++;

    
    if(Hit == 1){
        HitCounts_III[momentumRange]++; 
    }

    if(total_energy_deposition > (mean - 0.3) && total_energy_deposition < (mean + 0.3) ){
        //edep_eff_0[momentumRange]+= total_energy_deposition;
        edep_eff_0[momentumRange]++;
    } 

    if(total_energy_deposition >(mean - stddev) && total_energy_deposition < (mean + stddev) ){
        //edep_eff_1[momentumRange]+= total_energy_deposition;
        edep_eff_1[momentumRange]++;
    } 

    if(total_energy_deposition > (mean - 2*stddev) && total_energy_deposition < (mean + 2*stddev) ){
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







TCanvas* canvas_42 = new TCanvas("canvas_42", "Efficiency with energy deposition and sigmas", 1600, 1200);
   TGraph* graph_42 = new TGraph(xValues_III.size(), &xValues_III[0], &yValues_E_eff_0[0]);
   TGraph* graph_43 = new TGraph(xValues_III.size(), &xValues_III[0], &yValues_E_eff_1[0]);
   TGraph* graph_44 = new TGraph(xValues_III.size(), &xValues_III[0], &yValues_E_eff_2[0]);
   
   graph_44->SetTitle("Eficiencia de deteccion por Rangos de energia depositada - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");

   graph_44->SetMarkerStyle(47);
   graph_44->SetMarkerColor(kGreen-3); 
   graph_44->SetMarkerSize(3.5);
   graph_44->GetXaxis()->SetTitle("Momento transverso [GeV/c]");

   graph_44->GetYaxis()->SetTitle("Eficiencia [%]");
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
   TLegend* legend_42 = new TLegend(0.70, 0.15, 0.93, 0.33);
   legend_42->AddEntry(graph_42,Form( "Energias en promedio #bar{x} = %.2f MeV",mean), "lp");
   legend_42->AddEntry(graph_43,Form( "Energias en #bar{x} #pm  #sigma = %.2f #pm %.2f MeV", mean, stddev), "lp");
   legend_42->AddEntry(graph_44,Form( "Energias en #bar{x} #pm 2#sigma = %.2f #pm %.2f MeV", mean, 2*stddev), "lp");
   legend_42->Draw();

   canvas_42->SetGrid();
   canvas_42->Update();
    canvas_42->SaveAs("figures_gap_mu_prime/eff_edep_10gap_muones.png");







//(14.1) Capa B

 vector<Double_t> edep_eff_0_B(20, 0); 
 vector<Double_t> edep_eff_1_B(20, 0);
 vector<Double_t> edep_eff_2_B(20, 0);

 for (Long64_t i = 0; i < nEntries; ++i) {

    tree->GetEntry(i);
    int momentumRange = -1;


    for (int j = 0; j < 20; ++j) {
        if (p_t >= momentumEdges_III[j] && p_t < momentumEdges_III[j+1]) {
            momentumRange = j;
            break;
            }
        }

    
    if(Hit == 1){ 

    if(total_edep_layer_B > (mean_B - 0.2) && total_edep_layer_B < (mean_B + 0.2) ){
        edep_eff_0_B[momentumRange]++;
    } 

    if(total_edep_layer_B >(mean_B - stddev_B) && total_edep_layer_B < (mean_B + stddev_B) ){
        edep_eff_1_B[momentumRange]++;
    } 

    if(total_edep_layer_B > (mean_B - 2*stddev_B) && total_edep_layer_B < (mean_B + 2*stddev_B) ){
        edep_eff_2_B[momentumRange]++;
    } 
 }

}

vector<Double_t> yValues_E_eff_0_B;
vector<Double_t> yValues_E_eff_1_B;
vector<Double_t> yValues_E_eff_2_B;


cout << "\n"<< endl; 
cout << "EFICIENCIA CON ENERGÍA X Capa B"<< endl; 
cout << "\n"<< endl; 


for (int i = 0; i < 20; ++i) {


        double eff_e0_B =  (edep_eff_0_B[i] / momentumCounts_III[i] ) * 100;
         if(eff_e0_B >0){
        yValues_E_eff_0_B.push_back(eff_e0_B);
        }
        else {
            double zero = 0;
            yValues_E_eff_0_B.push_back(zero);
        }
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
             << " GeV/c):     " << edep_eff_0_B[i] << " energías ,   " << momentumCounts_III[i] << "  momentos en el rango . " 
             << "       Eficiencia:     " << eff_e0_B << " %. " << endl; 
    }



cout << "\n"<< endl; 
cout << "EFICIENCIA CON ENERGÍA X ± SIGMA Capa B"<< endl;
cout << "\n"<< endl; 
for (int i = 0; i < 20; ++i) {
        double eff_e1_B =  (edep_eff_1_B[i] / momentumCounts_III[i] ) * 100;
         if(eff_e1_B >0){
        yValues_E_eff_1_B.push_back(eff_e1_B);
        }
        else {
            double zero = 0;
            yValues_E_eff_1_B.push_back(zero);
        }
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
             << " GeV/c):     " << edep_eff_1_B[i] << " energías ,   " << momentumCounts_III[i] << "  momentos en el rango . " 
             << "       Eficiencia:     " << eff_e1_B << " %. " << endl; 
    }



cout << "\n"<< endl; 
cout << "EFICIENCIA CON ENERGÍA X ± 2 * SIGMA Capa B"<< endl;
cout << "\n"<< endl; 
for (int i = 0; i < 20; ++i) {
        double eff_e2_B =  (edep_eff_2_B[i] / momentumCounts_III[i] ) * 100;
        if(eff_e2_B >0){
        yValues_E_eff_2_B.push_back(eff_e2_B);
        }
        else {
            double zero = 0;
            yValues_E_eff_2_B.push_back(zero);
        }
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
             << " GeV/c):     " << edep_eff_2_B[i] << " energías ,   " << momentumCounts_III[i] << "  momentos en el rango . " 
             << "       Eficiencia:     " << eff_e2_B << " %. " << endl; 
    }

cout << "\n"<< endl; 







TCanvas* canvas_42_B = new TCanvas("canvas_42_B", "Efficiency with energy deposition and sigmas", 1600, 1200);
   TGraph* graph_42_B = new TGraph(xValues_III.size(), &xValues_III[0], &yValues_E_eff_0_B[0]);
   TGraph* graph_43_B = new TGraph(xValues_III.size(), &xValues_III[0], &yValues_E_eff_1_B[0]);
   TGraph* graph_44_B = new TGraph(xValues_III.size(), &xValues_III[0], &yValues_E_eff_2_B[0]);
   
   graph_44_B->SetTitle("Eficiencia de deteccion por Rangos de energia depositada en Capa B - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");

   graph_44_B->SetMarkerStyle(47);
   graph_44_B->SetMarkerColor(kGreen-3); 
   graph_44_B->SetMarkerSize(3.5);
   graph_44_B->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
   graph_44_B->GetYaxis()->SetTitle("Eficiencia [%]");
   graph_44_B->Draw("AP");


   graph_42_B->SetMarkerStyle(20);
   graph_42_B->SetMarkerColor(kRed); 
   graph_42_B->SetMarkerSize(3);
   graph_42_B->Draw("P SAME");

   graph_43_B->SetMarkerStyle(34);
   graph_43_B->SetMarkerColor(kAzure+7); 
   graph_43_B->SetMarkerSize(3);
   graph_43_B->Draw("P SAME");


   // Añadir leyenda
   TLegend* legend_42_B = new TLegend(0.70, 0.15, 0.93, 0.33);
   legend_42_B->AddEntry(graph_42_B,Form( "Energias en promedio #bar{x} = %.2f MeV",mean_B), "lp");
   legend_42_B->AddEntry(graph_43_B, Form("Energia en #bar{x} #pm #sigma = %.2f #pm %.2f MeV", mean_B, stddev_B), "lp");
   legend_42_B->AddEntry(graph_44_B,Form("Energia en #bar{x} #pm 2#sigma = %.2f #pm %.2f MeV", mean_B, 2*stddev_B), "lp");
   legend_42_B->Draw();

   canvas_42_B->SetGrid();
   canvas_42_B->Update();
   canvas_42_B->SaveAs("figures_gap_mu_prime/eff_edep_B_10gap_muones.png");











// (15) ================================================================= EFICIENCIA CON FOTONES DETECTADOS ================================================================= 
//vector<int> HitCounts_IV(20, 0);
vector<int> momentumCounts_IV(20, 0); 

std::vector<double> momentumEdges_IV = {0.10, 0.22, 0.34, 0.46, 0.58, 0.7, 0.82, 0.94, 1.06, 1.18, 1.30, 1.42, 1.54, 1.66, 1.78, 1.9, 2.02, 2.14, 2.26, 2.38, 2.50};


vector <Double_t> detected_eff_0(20, 0.0);
vector <Double_t> detected_eff_1(20, 0.0);
vector <Double_t> detected_eff_2(20, 0.0);


 for (Long64_t i = 0; i < nEntries; ++i) {

    tree->GetEntry(i);
    int momentumRange = -1;

    for (int j = 0; j < 20; ++j) {
        if (p_t >= momentumEdges_IV[j] && p_t < momentumEdges_IV[j+1]) {
            momentumRange = j;
            break;
            }
        }

    momentumCounts_IV[momentumRange]++;

    


    if(total_detected_gammas > (mean_det - 125) && total_detected_gammas < (mean_det + 125) ){
        
        detected_eff_0[momentumRange]++;
    } 

    if(total_detected_gammas >(mean_det - stddev_det) && total_detected_gammas < (mean_det + stddev_det) ){
  
        detected_eff_1[momentumRange]++;
    } 

    if(total_detected_gammas > (mean_det - 2*stddev_det) && total_detected_gammas < (mean_det + 2*stddev_det) ){
  
        detected_eff_2[momentumRange]++;
    } 

}


vector<Double_t> yValues_det_eff_0;
vector<Double_t> yValues_det_eff_1;
vector<Double_t> yValues_det_eff_2;
vector<Double_t> xValues_IV; 

cout << "\n"<< endl; 
cout << "EFICIENCIA CON FOTONES DETECTADOS X"<< endl; 
cout << "\n"<< endl; 


for (int i = 0; i < 20; ++i) {

        Double_t momento_4 = (i * 0.12) + 0.1 ;
        xValues_IV.push_back(momento_4);


        double eff_det0 =  (detected_eff_0[i] / momentumCounts_IV[i] ) * 100;
         if(eff_det0 > 0){
        yValues_det_eff_0.push_back(eff_det0);
        }
        else {
            double zero = 0;
            yValues_det_eff_0.push_back(zero);
        }
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
             << " GeV/c ):     " << detected_eff_0[i] << " fotones detectados ,   " << momentumCounts_IV[i] << "  momentos en el rango . " 
             << "       Eficiencia:     " << eff_det0 << " %. " << endl; 
    }



cout << "\n"<< endl; 
cout << "EFICIENCIA CON FOTONES DETECTADOS X ± SIGMA"<< endl;
cout << "\n"<< endl; 
for (int i = 0; i < 20; ++i) {
        double eff_det1 =  (detected_eff_1[i] / momentumCounts_IV[i] ) * 100;
         if(eff_det1 >0){
        yValues_det_eff_1.push_back(eff_det1);
        }
        else {
            double zero = 0;
            yValues_det_eff_1.push_back(zero);
        }
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
             << " GeV/c ):     " << detected_eff_1[i] << " fotones detectados ,   " << momentumCounts_IV[i] << "  momentos en el rango . " 
             << "       Eficiencia:     " << eff_det1 << " %. " << endl; 
    }



cout << "\n"<< endl; 
cout << "EFICIENCIA CON FOTONES DETECTADOS X ± 2 * SIGMA"<< endl;
cout << "\n"<< endl; 
for (int i = 0; i < 20; ++i) {
        double eff_det2 =  (detected_eff_2[i] / momentumCounts_IV[i] ) * 100;
        if(eff_det2 >0){
        yValues_det_eff_2.push_back(eff_det2);
        }
        else {
            double zero = 0;
            yValues_det_eff_2.push_back(zero);
        }
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
             << " GeV/c ):     " << detected_eff_2[i] << " fotones detectados ,   " << momentumCounts_IV[i] << "  momentos en el rango . " 
             << "       Eficiencia:     " << eff_det2 << " %. " << endl; 
    }

cout << "\n"<< endl; 







TCanvas* canvas_45 = new TCanvas("canvas_45", "Efficiency with detected photons and sigmas", 1600, 1200);
   TGraph* graph_45 = new TGraph(xValues_IV.size(), &xValues_IV[0], &yValues_det_eff_0[0]);
   TGraph* graph_46 = new TGraph(xValues_IV.size(), &xValues_IV[0], &yValues_det_eff_1[0]);
   TGraph* graph_47 = new TGraph(xValues_IV.size(), &xValues_IV[0], &yValues_det_eff_2[0]);
   
   graph_47->SetTitle("Eficiencia de deteccion por Rangos de fotones detectados - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");

   graph_47->SetMarkerStyle(47);
   graph_47->SetMarkerColor(kGreen-3); 
   graph_47->SetMarkerSize(3.5);
   graph_47->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
   graph_47->GetYaxis()->SetTitle("Eficiencia [%]");
   graph_47->Draw("AP");


   graph_45->SetMarkerStyle(20);
   graph_45->SetMarkerColor(kRed); 
   graph_45->SetMarkerSize(3);
   graph_45->Draw("P SAME");

   graph_46->SetMarkerStyle(34);
   graph_46->SetMarkerColor(kAzure+7); 
   graph_46->SetMarkerSize(3);
   graph_46->Draw("P SAME");


   // Añadir leyenda
   TLegend* legend_45 = new TLegend(0.58, 0.12, 0.95, 0.32);
   legend_45->AddEntry(graph_45, Form("#gamma detectados en #bar{x} = %.1f", mean_det), "lp");
   legend_45->AddEntry(graph_46, Form("#gamma detectados en  #bar{x} #pm #sigma = %.1f #pm %.1f", mean_det, stddev_det), "lp");
   legend_45->AddEntry(graph_47, Form("#gamma detectados en #bar{x} #pm 2#sigma = %.1f #pm  %.1f", mean_det, 2*stddev_det), "lp");
   legend_45->SetBorderSize(1);
   legend_45->SetFillStyle(1001);
   legend_45->SetFillColor(kWhite);
   legend_45->SetTextSize(0.02); 
   legend_45->SetTextFont(42); 
   legend_45->Draw();

   canvas_45->SetGrid();
   canvas_45->Update();
    canvas_45->SaveAs("figures_gap_mu_prime/eff_gammas_detectadas_10gap_muones.png");




// (15.1) Capa B

vector <Double_t> detected_eff_0_B(20, 0.0);
vector <Double_t> detected_eff_1_B(20, 0.0);
vector <Double_t> detected_eff_2_B(20, 0.0);


 for (Long64_t i = 0; i < nEntries; ++i) {

    tree->GetEntry(i);
    int momentumRange = -1;

    for (int j = 0; j < 20; ++j) {
        if (p_t >= momentumEdges_IV[j] && p_t < momentumEdges_IV[j+1]) {
            momentumRange = j;
            break;
            }
        }

    
    if(Hit == 1){

    if(total_detected_photons_layer_B > (mean_det_B - 80) && total_detected_photons_layer_B < (mean_det_B + 80) ){
        
        detected_eff_0_B[momentumRange]++;
    } 

    if(total_detected_photons_layer_B >(mean_det_B - stddev_det_B) && total_detected_photons_layer_B < (mean_det_B + stddev_det_B) ){
  
        detected_eff_1_B[momentumRange]++;
    } 

    if(total_detected_photons_layer_B > (mean_det_B - 2*stddev_det_B) && total_detected_photons_layer_B < (mean_det_B + 2*stddev_det_B) ){
  
        detected_eff_2_B[momentumRange]++;
    }
 }  

}


vector<Double_t> yValues_det_eff_0_B;
vector<Double_t> yValues_det_eff_1_B;
vector<Double_t> yValues_det_eff_2_B;


cout << "\n"<< endl; 
cout << "EFICIENCIA CON FOTONES DETECTADOS X Capa B"<< endl; 
cout << "\n"<< endl; 


for (int i = 0; i < 20; ++i) {



        double eff_det0_B =  (detected_eff_0_B[i] / momentumCounts_IV[i] ) * 100;
         if(eff_det0_B > 0){
        yValues_det_eff_0_B.push_back(eff_det0_B);
        }
        else {
            double zero = 0;
            yValues_det_eff_0_B.push_back(zero);
        }
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
             << " GeV/c ):     " << detected_eff_0_B[i] << " fotones detectados ,   " << momentumCounts_IV[i] << "  momentos en el rango . " 
             << "       Eficiencia:     " << eff_det0_B << " %. " << endl; 
    }



cout << "\n"<< endl; 
cout << "EFICIENCIA CON FOTONES DETECTADOS X ± SIGMA Capa B"<< endl;
cout << "\n"<< endl; 
for (int i = 0; i < 20; ++i) {
        double eff_det1_B =  (detected_eff_1_B[i] / momentumCounts_IV[i] ) * 100;
         if(eff_det1_B >0){
        yValues_det_eff_1_B.push_back(eff_det1_B);
        }
        else {
            double zero = 0;
            yValues_det_eff_1_B.push_back(zero);
        }
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
             << " GeV/c ):     " << detected_eff_1_B[i] << " fotones detectados ,   " << momentumCounts_IV[i] << "  momentos en el rango . " 
             << "       Eficiencia:     " << eff_det1_B << " %. " << endl; 
    }



cout << "\n"<< endl; 
cout << "EFICIENCIA CON FOTONES DETECTADOS X ± 2 * SIGMA Capa B"<< endl;
cout << "\n"<< endl; 
for (int i = 0; i < 20; ++i) {
        double eff_det2_B =  (detected_eff_2_B[i] / momentumCounts_IV[i] ) * 100;
        if(eff_det2_B >0){
        yValues_det_eff_2_B.push_back(eff_det2_B);
        }
        else {
            double zero = 0;
            yValues_det_eff_2_B.push_back(zero);
        }
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
             << " GeV/c ):     " << detected_eff_2_B[i] << " fotones detectados ,   " << momentumCounts_IV[i] << "  momentos en el rango . " 
             << "       Eficiencia:     " << eff_det2_B << " %. " << endl; 
    }

cout << "\n"<< endl; 







TCanvas* canvas_45_B = new TCanvas("canvas_45_B", "Efficiency with detected photons and sigmas in B", 1600, 1200);
   TGraph* graph_45_B = new TGraph(xValues_IV.size(), &xValues_IV[0], &yValues_det_eff_0_B[0]);
   TGraph* graph_46_B = new TGraph(xValues_IV.size(), &xValues_IV[0], &yValues_det_eff_1_B[0]);
   TGraph* graph_47_B = new TGraph(xValues_IV.size(), &xValues_IV[0], &yValues_det_eff_2_B[0]);
   
   graph_47_B->SetTitle("Eficiencia de deteccion por Rangos de fotones detectados en capa B - Absorbedor 70 cm - Gap 10 cm - 3 Fibras Muones");

   graph_47_B->SetMarkerStyle(47);
   graph_47_B->SetMarkerColor(kGreen-3); 
   graph_47_B->SetMarkerSize(3.5);
   graph_47_B->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
   graph_47_B->GetYaxis()->SetTitle("Eficiencia [%]");
   graph_47_B->Draw("AP");


   graph_45_B->SetMarkerStyle(20);
   graph_45_B->SetMarkerColor(kRed); 
   graph_45_B->SetMarkerSize(3);
   graph_45_B->Draw("P SAME");

   graph_46_B->SetMarkerStyle(34);
   graph_46_B->SetMarkerColor(kAzure+7); 
   graph_46_B->SetMarkerSize(3);
   graph_46_B->Draw("P SAME");


   // Añadir leyenda
   TLegend* legend_45_B = new TLegend(0.7, 0.7, 0.9, 0.9);
   legend_45_B->AddEntry(graph_45_B, "Fotones detectados en el promedio", "lp");
   legend_45_B->AddEntry(graph_46_B, "promedio ± 1 * simga", "lp");
   legend_45_B->AddEntry(graph_47_B, "promedio ± 2 * simga", "lp");
   legend_45_B->Draw();

   canvas_45_B->SetGrid();
   canvas_45_B->Update();
   canvas_45_B->SaveAs("figures_gap_mu_prime/eff_gammas_detectadas_B_10gap_muones.png");


}
