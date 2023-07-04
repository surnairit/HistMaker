#include "../Code/Result.cxx"
#include "../Code/Combiner.cxx"

void test() {
  
  vector<string> cats = {"Stat","Sys"};

  Result* wel = new Result("el","ptw");
  wel->setCategoryList(cats);
  wel->readIn("../Data/output_sqrts13_iter3_WminusenuSelection_Inclusive_December.txt");

  Result* wmu = new Result("mu","ptw");
  wmu->setCategoryList(cats);
  wmu->readIn("../Data/output_sqrts13_iter3_WminusmunuSelection_Inclusive_December.txt");

  // // test manipulations (sums, ratios, integral...)
  
  Result* r = wel->divide(*wmu);
  Result* s = wel->add(*wmu);
  Result* t = wel->integrate();
  Result* a = wel->asymmetry(*wmu);
  
  // write out
  
  // ... text
  
  wel->writeText("wel.txt");
  wmu->writeText("wmu.txt"); // "closure"

  r->writeText("r.txt");
  s->writeText("s.txt");
  t->writeText("t.txt");
  a->writeText("a.txt");
  
  // ... ROOT
  
  wel->writeRoot("wel.root");
  wmu->writeRoot("wmu.root");

  // Combine
  
  vector<Result*> vres;
  vres.push_back(wmu);
  vres.push_back(wel);
  
  Combiner cmb(vres);
  cmb.combine();

  cmb.getCombinedResult()->checkConsistency();
  cmb.getCombinedResult()->writeText("cmb.txt");
  cmb.getCombinedResult()->writeRoot("cmb.root");

  
}

