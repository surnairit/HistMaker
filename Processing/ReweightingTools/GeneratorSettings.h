#ifndef GENERATORSETTINGS
#define GENERATORSETTINGS

namespace GeneratorSettings {

enum Generators {
    None,
    Pythia6,
    Pythia8,
    Powheg,
    PowhegRW,
    Alpgen,
    Sherpa,
    McAtNlo
};

const double emCouplings[8] = {-1.,        1. / 128.8, 1. / 128.8, 1. / 127.9,
                               1. / 127.9, 1. / 132.3, 1. / 128.8, 1. / 137.0};
const double zMass[8] = {-1.,     91.1876, 91.1876, 91.1876,
                         91.1876, 91.1880, 91.1876, 91.1876};
const double zWidth[8] = {-1.,    2.4812, 2.5075, 2.4952,
                          2.4952, 2.4409, 2.4952, 2.4952};
const double wMass[8] = {-1.,    80.399, 80.399, 80.399,
                         80.399, 80.419, 80.399, 80.399};
const double wWidth[8] = {-1., 2.072, 2.096, 2.085, 2.085, 2.047, 2.085, 2.085};
const int isFixedWidth[8] = {-1, 0, 0, 1, 0, 1, 1, 1};

}  // namespace GeneratorSettings

#endif
