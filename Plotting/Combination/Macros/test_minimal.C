#include "../Code/Result.cxx"
#include "../Code/Combiner.cxx"

void test_minimal() {
  
  vector<string> cats = {"Stat","Sys"};

  Result* wel = new Result("el","ptw", true);
  wel->setCategoryList(cats);
  wel->readIn("../Data/test_electron.txt");

  wel->checkConsistency();

  Result* wmu = new Result("mu","ptw", true);
  wmu->setCategoryList(cats);
  wmu->readIn("../Data/test_muon.txt");

  // // test manipulations (sums, ratios, integral...)
  
  Result* r = wel->divide(*wmu);
  Result* s = wel->add(*wmu);
  
  // write out
  
  // ... text
  
  wel->writeText("wel.txt");
  wmu->writeText("wmu.txt"); // "closure"

  r->writeText("r.txt");
  s->writeText("s.txt");
  
  // ... ROOT
  
  wel->writeRoot("wel.root");
  wmu->writeRoot("wmu.root");

  // Combine
  
  vector<Result*> vres;
  vres.push_back(wmu);
  vres.push_back(wel);
  
  Combiner cmb(vres, true);
  cmb.combine();

  cmb.getCombinedResult()->checkConsistency();
  cmb.getCombinedResult()->writeText("cmb.txt");  
  cmb.getCombinedResult()->writeRoot("cmb.root");
  
}

