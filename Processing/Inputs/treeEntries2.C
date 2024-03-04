void treeEntries2(string samples, string list) {

    ifstream ifs(samples.c_str());
    string line;
    TChain chain("treeAnaWZ");

    while (getline(ifs, line)) {

        chain.Add(line.c_str());
        cout << line << " " << chain.GetEntries() << endl;
    }

    cout << chain.GetEntries() << endl;

    ofstream ofs(list.c_str());
    ofs << samples << " " << chain.GetEntries() << endl;
    ofs.close();
}
