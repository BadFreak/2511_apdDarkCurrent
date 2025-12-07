// read_save_data.C
// ROOT 脚本读取 CSV 数据并保存为 ROOT 文件

void read_apd_factory_data() {
    // 方法1: 使用 TTree::ReadFile (推荐)
    TTree *tree = new TTree("apdTree", "APD Factory Data");
    
    // 读取 CSV 文件
    // 格式说明: 序号/I:Vb/F:Vr/F:Id/F
    // /I = Integer, /F = Float
    tree->ReadFile("apd_8664_factory.csv", "APDNo/I:Vb/F:Vr/F:Id/F", ',');
    
    // 显示前几行数据
    cout << "\n=== 前3行数据 ===" << endl;
    tree->Scan("APDNo:Vb:Vr:Id", "", "", 3);
    
    // 创建 ROOT 文件并保存树
    TFile *outputFile = new TFile("apd_8664_factory.root", "RECREATE");
    tree->Write();
    outputFile->Close();
    
    cout << "\n数据已成功保存到 apd_8664_factory.root 文件!" << endl;
    
    // 清理内存
    delete outputFile;
}