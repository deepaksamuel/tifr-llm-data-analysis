// g++ -o analysis ino_analysis.cpp main.cpp `root-config --glibs --cflags`
//./analysis.out
// or
// g++ -o analysis convert_ascii.cpp main.cpp `root-config --glibs --cflags`
//./analysis.out
// enable header files accordingly
// On GPU
// /opt/rh/devtoolset-11/root/bin/g++ -o analysis convert_ascii.cpp main.cpp `root-config --glibs --cflags`
#include <TTree.h>
#include <TFile.h>
#include <iostream>
#include <filesystem>
// #include "ino_analysis.h"
#include "convert_ascii.h"
#include "TMVA/Tools.h"
#include "TMVA/Reader.h"
#include "TMVA/MethodCuts.h"

using namespace TMVA;
using namespace ::std;
int main(int argc, char *argv[])
{
    // TString input = "INORUN_20160819_053749.ire"; // input file
    // TString input = "/home/samuel/software/GitHub/tifr-llm-data-analysis/INORUN_20160819_053749.ire"; // input file
    // output will be stored as out.fit.// This name can be changed in ino_analysis.cpp
    TString input = "";
    TString output_folder = "";
    if (argc == 3)
    {
        input = argv[1];
        output_folder = argv[2];
    }
    else
    {
        cout << "Please provide input file name followed by output folder" << endl;
        exit(-1);
    }
    std::unique_ptr<TFile> file(TFile::Open(input));
    if (!file || file->IsZombie())
    {
        std::cerr << "Error opening file" << endl;
        exit(-1);
    }

    TString tok;
    TString fileName;
    Ssiz_t from = 0;
    while (input.Tokenize(tok, from, "/"))
    {
        if (tok.Length() != 0)
            fileName = tok;
    }
        
    // // Convert to std::string
    // std::string fullPath = input.Data();
    // // Find last directory separator
    // size_t lastSlash = fullPath.find_last_of("/\\");
    // std::string filName = (lastSlash != std::string::npos) 
    //                       ? fullPath.substr(lastSlash + 1) 
    //                       : fullPath;

    // std::string justFileName = filePath.filename().string();
    // // cout << "Input file: " << fileName << endl;
    // cout << "Input file: " << justFileName << endl;

    TString outFile = fileName.ReplaceAll(".ire", ".csv");
    cout << "output file: " << outFile << endl;

    TTree *T = (TTree *)file->Get("evetree");
    int N = T->GetEntries();
    cout << N << " entries in file " << input << endl;

    // ino_analysis *a = new ino_analysis(T); // enable this line for angle analysis
    convert_ascii *a = new convert_ascii(T); // enable this line for writing ino data to ascii (only enum, event hits and timestamps)
    a->setOutFileName(outFile.Prepend("/").Prepend(output_folder));              // or  a->setOutFileName(input+".fit") for ino_analysis class
    a->Init(T);
    a->SlaveBegin(T);

    for (int i = 0; i < N; i++)
    {
        a->Process(i);
        if (i % 5000 == 0)
            cout << (float)i / N * 100 << "% entries processed..." << endl;
    }

    cout << "Processing completed..." << endl;
    cout << "Output written to " << outFile << endl;
    a->SlaveTerminate();

    return 0;
}