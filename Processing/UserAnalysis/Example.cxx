
#ifndef EXAMPLE_CXX
#define EXAMPLE_CXX

#include "Example.h"

Example::Example(MiniTreeMakerCommon* treeIn,
		 TransientTree* treeOut,
		 ConfigTool* config): UserBase(treeIn, treeOut, config) {

  m_AlgName = "Example";

}


bool Example::ExecuteBeforeSelection() {

  m_histAll->Fill( (*m_treeIn->u_pt)["el_loose_pfo"]/1000. );

  return true;

}


bool Example::ExecuteAfterSelection() {

  m_histSel->Fill( (*m_treeIn->u_pt)["el_loose_pfo"]/1000. );

  return true;

}


bool Example::ExecuteAfterSelectionFail() {


  return true;
}


bool Example::Initialize() {

  //Initialize your own histograms.

  m_histAll = new TH1F("plotAll","plotAll",100,0,100);
  m_histSel = new TH1F("plotSel","plotSel",100,0,100);

  return true;

}


bool Example::Finalize() {

  //Uncomment to create the folder that correspondto your algo and then wrtie your own histos.
  TDirectory* dir = gFile->mkdir( "Example" );
  dir->cd();
  gDirectory->pwd();

  m_histAll->Write();
  m_histSel->Write();

  return true;

}


#endif
