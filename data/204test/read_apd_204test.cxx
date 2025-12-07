#include <iostream>
#include "TTree.h"
#include "TFile.h"

void read_apd_204test() {
    // 使用TTree的ReadFile方法直接读取CSV
    TTree *tree = new TTree("originalAPDTree", "APD 204Test Data");
    
    // ReadFile会自动根据格式字符串解析CSV
    Long64_t nlines = tree->ReadFile("apd_8664_204test.csv", "APDNo/I:testChn/C:Id/D");
    
    std::cout << "成功读取 " << nlines << " 行数据" << std::endl;
    
    // 设置分支地址
    Int_t APDNo;
    Char_t testChn[2];
    Double_t Id;
    
    tree->SetBranchAddress("APDNo", &APDNo);
    tree->SetBranchAddress("testChn", testChn);
    tree->SetBranchAddress("Id", &Id);
    
    // 创建新树来存储处理后的数据
    TTree *processedTree = new TTree("APDTree", "Processed APD 204Test Data");
    Double_t processedId;
    processedTree->Branch("APDNo", &APDNo, "APDNo/I");
    processedTree->Branch("ProcessedId", &processedId, "ProcessedId/D");
    
    // 处理数据：A组减去18，B组保持不变
    Long64_t nEntries = tree->GetEntries();
    Int_t countA = 0, countB = 0;
    
    for (Long64_t i = 0; i < nEntries; i++) {
        tree->GetEntry(i);
        
        if (testChn[0] == 'A') {
            processedId = Id - 18.0;  // A组减去18
            countA++;
        } else if (testChn[0] == 'B') {
            processedId = Id;  // B组保持不变
            countB++;
        }
        
        processedTree->Fill();
    }
    
    std::cout << "处理完成：" << std::endl;
    std::cout << "A组数据点: " << countA << " 个 (已减去18)" << std::endl;
    std::cout << "B组数据点: " << countB << " 个 (保持不变)" << std::endl;
    std::cout << "处理后树条目数: " << processedTree->GetEntries() << std::endl;
    
    // 保存到ROOT文件
    TFile *file = new TFile("apd_8664_204test.root", "RECREATE");
    tree->Write("OriginalTree");
    processedTree->Write("ProcessedTree");
    file->Close();
    
    delete file;
}