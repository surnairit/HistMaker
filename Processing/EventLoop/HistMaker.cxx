#include "EventLoop.h"
#include "StdArg.hpp"

// git info (defined in the CMakeLists.txt)
#ifndef GIT_COMMIT_HASH
#define GIT_COMMIT_HASH "?"
#endif
#ifndef GIT_BRANCH
#define GIT_BRANCH "?"
#endif
#ifndef GIT_TAG
#define GIT_TAG "?"
#endif

int main(int argc, char **argv) {
    // welcome message
    cout << "Welcome to HistMaker." << endl;
    string git_tag(GIT_TAG);
    string git_commit(GIT_COMMIT_HASH);
    if (git_tag != git_commit) {
        cout << "git tag: " << git_tag << endl;
    }
    cout << "git info: commit " << git_commit << " (from branch "
         << string(GIT_BRANCH) << ")" << endl;
    cout << "Compiled on " << __DATE__ << " at " << __TIME__ << endl;

    // default options

    string config = "wenuanalysis.config", reconf = "none";
    string confpath = "default";
    string inputs = "input.txt";
    long long int first = 0;
    long long int last = -1;
    bool isMC = false;
    double sqrts = 5.;  // TeV!
    bool optinc = false;
    string outfile = "output.root";

    int year = 9999;

    // parse the command line
    StdArg arg(argc, argv);
    arg.keys << "--config"
             << "--reconf"
             << "--confpath"
             << "--inputs"
             << "--first"
             << "--last"
             << "--outfile"
             << "--isMC"
             << "--sqrts"
             << "--optincludes";
    arg.flags << "--help"
              << "-h";
    arg.Process();

    if (arg.Key("--config"))
        config = arg.Get<string>("--config");
    if (arg.Key("--reconf"))
        reconf = arg.Get<string>("--reconf");
    if (arg.Key("--confpath"))
        confpath = arg.Get<string>("--confpath");
    if (arg.Key("--inputs"))
        inputs = arg.Get<string>("--inputs");
    if (arg.Key("--first"))
        first = arg.Get<long long int>("--first");
    if (arg.Key("--last"))
        last = arg.Get<long long int>("--last");
    if (arg.Key("--outfile"))
        outfile = arg.Get<string>("--outfile");
    if (arg.Key("--optincludes"))
        optinc = arg.Get<bool>("--optincludes");

    if (argc == 1 || arg.Flag("-h") || arg.Flag("--help")) {
        arg.PrintHelp();
        return 0;
    }

    // set path to configuration files

    if (confpath == "default") {
        confpath = getenv("WZDIR");
        confpath += "/Config/";
    }
    confpath += "/";
    setenv("CONFPATH", confpath.c_str(), 1);

    // setup data type and roots

    if (arg.Key("--isMC") && arg.Key("--sqrts")) {
        isMC = arg.Get<bool>("--isMC");
        sqrts = arg.Get<double>("--sqrts");
    } else if (inputs.find("mc16_5TeV") != string::npos) {
        isMC = true;
        sqrts = 5.;
        year = 2017;
    } else if (inputs.find("mc16_13TeV") != string::npos) {
        isMC = true;
        sqrts = 13.;
        if (inputs.find("r10244") != string::npos) {
            year = 2017;
        } else if (inputs.find("r11165") != string::npos) {
            year = 2018;
        } else {
            cout << "Error: cannot detect MC year from input name " << inputs
                 << endl;
            return 99;
        }
    } else if (inputs.find("data") != string::npos) {
        isMC = false;
        if (inputs.find("13TeV") != string::npos) {
            sqrts = 13.;
            if (inputs.find("data17") != string::npos) {
                year = 2017;
            } else if (inputs.find("data18") != string::npos) {
                year = 2018;
            } else {
                cout << "Error: cannot detect data year from input name "
                     << inputs << endl;
                return 99;
            }
        } else if (inputs.find("5TeV") != string::npos) {
            sqrts = 5.;
            year = 2017;
        }
    } else {
        cout << "Error: cannot detect data/MC and sqrt(s) from input name "
             << inputs << endl;
        cout << "Consider using explicit --isMC and --sqrts options." << endl;
        return 99;
    }

    // summarize

    cout << endl;
    cout << "HistMaker : run parameters" << endl;
    cout << " - Main config file :        " << config << endl;
    if (reconf != "none")
        cout << "      ( Modifier(s) :        " << reconf << " )" << endl;
    cout << " - Path to included files :  " << confpath << endl;
    cout << " - Input files :             " << inputs << endl;
    cout << " - First event :             " << first << endl;
    cout << " - Last event :              " << last << endl;
    cout << " - isMC :                    " << isMC << endl;
    cout << " - sqrts :                   " << sqrts << " (in TeV!)" << endl;
    cout << " - year :                    " << year << endl;
    cout << " - optincludes :             " << optinc << endl;
    cout << " - Output file :             " << outfile << endl;
    cout << endl;

    // process
    TH1::AddDirectory(false);
    ConfigTool::setOptInclude(optinc);

    EventLoop hm(inputs);

    hm.Initialise(config, reconf, confpath, isMC, sqrts, year);
    hm.Process(first, last);
    hm.Finalise(outfile);

    // save arguments to output file
    TFile *tf = TFile::Open(outfile.c_str(), "UPDATE");
    TTree *tr = new TTree("cmdline_args", "Command-line arguments");
    tr->Branch("config", &config);
    tr->Branch("reconf", &reconf);
    tr->Branch("confpath", &confpath);
    tr->Branch("inputs", &inputs);
    tr->Branch("first_event", &first, "first_event/G");
    tr->Branch("last_event", &last, "last_event/G");
    tr->Branch("isMC", &isMC, "isMC/O");
    tr->Branch("sqrts", &sqrts, "sqrts/D");
    tr->Branch("optincludes", &optinc, "optincludes/O");
    tr->Branch("output", &outfile);
    tr->Fill();
    tr->Write();
    tf->Close();

    return 0;
}
