{
    ofstream ofs("entries.tmp");
    ofs << treeAnaWZ->GetEntries() << endl;
    ofs.close();
}
