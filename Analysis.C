 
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
#include <map>

void Analysis()
{

 

    //TFile *file = TFile::Open("mu-Output0.root", "READ"); 
    //TFile *file2 = TFile::Open("pi-Output0.root", "READ");
    TFile *file = TFile::Open("PIONESSIOutput0.root", "READ"); 
    TFile *file2 = TFile::Open("PIONESNOoutput0.root", "READ");
    

    TTree *tree = (TTree *)file->Get("Edep");
    TTree *tree2 = (TTree *)file2->Get("Edep");
    

    // Variables para almacenar datos
    std::vector<Double_t> energyDeposition(40, 0.0); // vector de 40 elementos iniciados en 0. Para la EDEP por barra
    Double_t particleMomentum = 0.0; // variable para almacenar el momento
    Double_t angle = 0.0;

    // Vincula las ramas del árbol
    for (int i = 0; i < 40; ++i) {
        std::stringstream colName; //crea un string para los nombres de las columnas
        colName << "Energy_Deposition_MeV_On_Bar_" << i; // se asgina el Energy blabla con el índice
        tree->SetBranchAddress(colName.str().c_str(), &energyDeposition[i]); // en el argumento convierte el string en un tipo C, 
                                                                             // Se asocia una variable con una branch del Ntuple.
                                                                             //El segundo argumento: the values from the corresponding branch will be stored in this memory location
    }
    tree->SetBranchAddress("Particle_Momentum_GeV", &particleMomentum);  // lo mismo pero como solo es una columna, sólo es uno. Vincula la rama al puntero
    tree->SetBranchAddress("angle", &angle);    


    // Vectores y estructuras para almacenar resultados
    std::vector<int> momentumCounts(20, 0); // (contador) 20 rangos de 0.5 GeV hasta 10 GeV
    std::vector<int> barsCountByMomentum(20, 0); // Contador de barras con energía depositada

    std::map<int, std::vector<int>> energyBarsByMomentum; // Mapa de momento a barras


    TH2D *edepmuonT = new TH2D("edepmuonT", "Energy Deposition [MeV] vs Muon Momentum [GeV] for Muons ",100, 0, 10, 100, 0, 5);
    
   
    // Recorre los evento
    Long64_t nEntries = tree->GetEntries();
    for (Long64_t i = 0; i < nEntries; ++i) {
        tree->GetEntry(i);

        // Identifica el rango del momento
        int momentumRange = static_cast<int>(particleMomentum / 0.5);

        if (momentumRange >= 0 && momentumRange < 20) {

            momentumCounts[momentumRange]++;

        }else {
            continue; // Saltar si el rango no es válido
        }


        // Identifica las barras con energía > 0
        std::vector<int> barsWithEnergy;

        for (int j = 0; j < 40; ++j) {
            if (energyDeposition[j] > 0) {
                barsWithEnergy.push_back(j);
            }
        }
         // Actualizar contador de barras con energía por rango de momento
        barsCountByMomentum[momentumRange] += barsWithEnergy.size(); //accede al elemento momentumRange del vector barsCountByMomentum
                                                                     //se incrementa el valor de dicho elemento por el tamaño del vector " barsWithEnergy "
                                                                     
        for (int bar : barsWithEnergy) {
                energyBarsByMomentum[momentumRange].push_back(bar);} //por cada barra en barsWithenergy, se vincula el indice de la barra
                                                                    // con el vector asociado con el rango de momento actual en el map energyBarsByMomentum       


     
    }

 Double_t totalEdep = 0.0;
        for(int k = 0; k < 40; ++k){
            totalEdep += energyDeposition[k];
        }
        if(totalEdep>0){
        edepmuonT->Fill(particleMomentum, totalEdep); // Asociar energía total al rango
        // Imprimir para depurar
        //std::cout << "Evento: " << i
                  //<< ", Momento: " << particleMomentum
                  //<< " GeV, Energía Total: " << totalEdep
                  //<< " MeV" << std::endl;
        }
    

    std::cout << "\nNúmero total de entradas en el histograma: " << edepmuonT->GetEntries() << std::endl;

     TCanvas* canvas2 = new TCanvas("Total Edep per Momentum ", "edep total  vs moentum ", 1600, 1200);
    canvas2->SetGrid();
    gStyle->SetOptStat(0);  
    edepmuonT->GetXaxis()->SetTitle("Particle Momentum [GeV]");
    edepmuonT->GetYaxis()->SetTitle("Total Energy Deposition [MeV]");
    edepmuonT->Draw("COLZ");
    canvas2->Update();



    std::vector<Double_t> xValues;
    std::vector<Double_t> yValues;

    for (int x = 0; x < 20; ++x){
        Double_t mom = x * 0.5 + 0.25;
        xValues.push_back(mom);
    

        int HalfBars =  barsCountByMomentum[x] / 2;
        Double_t efficiency = (static_cast<Double_t>(HalfBars) / momentumCounts[x]) * 100;
        yValues.push_back(efficiency);
    }


// Crear un TGraph para almacenar los puntos (momento, ángulo)
    TGraph *graph = new TGraph();

    // Iterar sobre todos los eventos
    for (int i = 0; i < nEntries; i++) {
        // Leer el evento
        tree->GetEntry(i);

        // Añadir el punto (momento, ángulo) al TGraph
        graph->SetPoint(i, particleMomentum, angle);
    }

    // Crear un lienzo (canvas) para dibujar el gráfico
    TCanvas *canvasangle = new TCanvas("c1", "Momentum vs Angle", 800, 600);

    // Establecer un estilo general para el gráfico
    graph->SetTitle("Momentum vs Angle;Momentum (GeV);Angle (radians)");
    graph->SetMarkerStyle(21);  // Estilo de marcador (punto)
    graph->SetMarkerColor(kBlue);  // Color de los puntos
    graph->SetMarkerSize(0.7);  // Tamaño de los puntos

    // Dibujar el gráfico
    graph->Draw("AP");

    // Configurar ejes
    graph->GetXaxis()->SetTitle("Momentum (GeV)");
    graph->GetYaxis()->SetTitle("Angle (radians)");

    // Mostrar el gráfico
    canvasangle->Update();
    canvasangle->Draw();



   // TCanvas* Efficiency_muons = new TCanvas("Efficiency_muons", "Efficiency vs Transverse momentum muons", 1600, 1200);
   //  TGraph* Effi_graph = new TGraph(xValues.size(), &xValues[0], &yValues[0]);
    // Effi_graph->SetTitle("Transverse momentum vs Detector Efficiency for Muons");
    // Effi_graph->SetMarkerStyle(20);
    // Effi_graph->SetMarkerSize(1.0);

    // Effi_graph->GetXaxis()->SetTitle("Transverse momentum [GeV/c]");
    // Effi_graph->GetYaxis()->SetTitle("Eff (%)");
    // Effi_graph->SetMarkerColor(kRed);
    // Efficiency_muons->SetGrid();

    // Effi_graph->Draw("AP");


    // Imprime los resultados
    std::cout << "\n (MUONES) Conteos de momento por rango (0.5 GeV):\n";
    for (size_t i = 0; i < momentumCounts.size(); ++i) {
        double rangeStart = i * 0.5;
        double rangeEnd = rangeStart + 0.5;
        std::cout << rangeStart << " - " << rangeEnd << " GeV: " << momentumCounts[i] << "\n";
    }

    // Imprimir conteos de barras con energía por rango de momento
     std::cout << "(MUONES) Number of bars with energy deposited by momentum range:" << std::endl;
     for (size_t i = 0; i < barsCountByMomentum.size(); ++i) {
         Double_t rangeStart = i * 0.5;
         Double_t rangeEnd = rangeStart + 0.5;
         std::cout << "Momentum range " << rangeStart << " to " << rangeEnd << " GeV: "
                   << barsCountByMomentum[i] << " bars" << std::endl;
     }
 //----------------------------------------------------------------------------------------------------


     // Variables para almacenar datos
    std::vector<Double_t> energyDeposition2(40, 0.0); // vector de 40 elementos iniciados en 0. Para la EDEP por barra
    Double_t particleMomentum2 = 0.0; // variable para almacenar el momento

    // Vincula las ramas del árbol
    for (int i = 0; i < 40; ++i) {
        std::stringstream colName2; //crea un string para los nombres de las columnas
        colName2 << "Energy_Deposition_MeV_On_Bar_" << i; // se asgina el Energy blabla con el índice
        tree2->SetBranchAddress(colName2.str().c_str(), &energyDeposition2[i]); // en el argumento convierte el string en un tipo C, 
                                                                             // Se asocia una variable con una branch del Ntuple.
                                                                             //El segundo argumento: the values from the corresponding branch will be stored in this memory location
    }
    tree2->SetBranchAddress("Particle_Momentum_GeV", &particleMomentum2);     // lo mismo pero como solo es una columna, sólo es uno. Vincula la rama al puntero


    // Vectores y estructuras para almacenar resultados
    std::vector<int> momentumCounts2(40, 0); // (contador) 20 rangos de 0.5 GeV hasta 10 GeV
    std::vector<int> barsCountByMomentum2(20, 0); // Contador de barras con energía depositada

    
    std::map<int, std::vector<int>> energyBarsByMomentum2; // Mapa de momento a barras
    std::vector<int> noEnergyEvents2; // Eventos sin energía depositada
   

    // Recorre los eventos
    Long64_t nEntries2 = tree2->GetEntries();
    for (Long64_t i = 0; i < nEntries2; ++i) {
        tree2->GetEntry(i);

        // Identifica el rango del momento
        int momentumRange = static_cast<int>(particleMomentum2 / 0.5);

        if (momentumRange >= 0 && momentumRange < 20) {

            momentumCounts2[momentumRange]++;

        }else {
            continue; // Saltar si el rango no es válido
        }

        // Identifica las barras con energía > 0
        std::vector<int> barsWithEnergy;

        for (int j = 0; j < 40; ++j) {
            if (energyDeposition2[j] > 0) {
                barsWithEnergy.push_back(j);
            }
        }

         // Actualizar contador de barras con energía por rango de momento
        barsCountByMomentum2[momentumRange] += barsWithEnergy.size(); //accede al elemento momentumRange del vector barsCountByMomentum
                                                                     //se incrementa el valor de dicho elemento por el tamaño del vector 
                                                                     // barsWithEnergy

        if (barsWithEnergy.empty()) {
            noEnergyEvents2.push_back(i); // Guarda eventos sin energía depositada
        } else {
            for (int bar : barsWithEnergy) {
                energyBarsByMomentum2[momentumRange].push_back(bar); //por cada barra en barsWithenergy, se vincula en indice de la barra
                                                                    // con el vector asociado con el rango de momento actual en el map energyBarsByMomentum 
            }
        }   
    }


    std::vector<Double_t> xValues2;
    std::vector<Double_t> yValues2;

    for (int x = 0; x < 20; ++x){
        Double_t mom = x * 0.5 + 0.25;
        xValues2.push_back(mom);
    

        int HalfBars =  barsCountByMomentum2[x] / 2;
        Double_t efficiency = (static_cast<Double_t>(HalfBars) / momentumCounts2[x]) * 100;
        yValues2.push_back(efficiency);
    }

   // TCanvas* Efficiency_pions = new TCanvas("Efficiency_pions", "Efficiency vs Transverse momentum pions", 1600, 1200);
   // TGraph* Effi_graph2 = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
   //  Effi_graph2->SetTitle("Transverse momentum vs Detector Efficiency for Pions");
   //  Effi_graph2->SetMarkerStyle(20);
   //  Effi_graph2->SetMarkerSize(1.0);
    
   //  Effi_graph2->GetXaxis()->SetTitle("Transverse momentum [GeV/c]");
   //  Effi_graph2->GetYaxis()->SetTitle("Eff (%)");
   //  Effi_graph2->SetMarkerColor(kBlue);
   //  Efficiency_pions->SetGrid();

   // Effi_graph2->Draw("AP");



     // Crear canvas y gráficos
    TCanvas* canvas = new TCanvas("Efficiency", "Efficiency vs Transverse Momentum", 1600, 1200);
    TGraph* graphMuons = new TGraph(xValues.size(), &xValues[0], &yValues[0]);
    TGraph* graphPions = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
    graphMuons->SetTitle("Efficiency vs Transverse Momentum");
    graphMuons->SetMarkerStyle(20);
    graphMuons->SetMarkerColor(kRed); 
    graphMuons->GetXaxis()->SetTitle("Transverse Momentum [GeV/c]");
    graphMuons->GetYaxis()->SetTitle("Efficiency [%]");
    graphMuons->Draw("AP");

    graphPions->SetMarkerStyle(21);
    graphPions->SetMarkerColor(kBlue);
    
    graphPions->Draw("P SAME");

    // Añadir leyenda
    TLegend* legend = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend->AddEntry(graphMuons, "Muons", "lp");
    legend->AddEntry(graphPions, "Pions", "lp");
    legend->Draw();

    canvas->SetGrid();
    canvas->Update();



    // Cierra el archivo
    file->Close();
    file2->Close();


}
