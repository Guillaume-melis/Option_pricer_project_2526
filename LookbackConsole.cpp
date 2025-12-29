// LookbackConsole.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#include <iostream>
#include <fstream>
#include <memory>
#include <cmath>

#include "Random.h"
#include "PayOffLookback.h"
#include "SimpleMCPath.h"
#include "SimpleMCPathGreeks.h"
#include "LookbackAnalytic.h"

using namespace std;

int main() {
    // ========== PARAMETRES ==========
    double S0, r, sigma, Expiry;
    unsigned long numPaths, numSteps;
    int useAntithetic;

    cout << "=== LOOKBACK OPTIONS PRICER ===" << endl;
    cout << "Enter S0 (spot): ";
    cin >> S0;
    cout << "Enter r (rate, e.g. 0.05): ";
    cin >> r;
    cout << "Enter sigma (vol, e.g. 0.2): ";
    cin >> sigma;
    cout << "Enter T (maturity in years): ";
    cin >> Expiry;
    cout << "Enter number of paths (e.g. 50000): ";
    cin >> numPaths;
    cout << "Enter number of time steps (e.g. 252): ";
    cin >> numSteps;
    cout << "Use antithetic variates? (0=no, 1=yes): ";
    cin >> useAntithetic;

    // Bump sizes for Greeks
    double hS = max(1e-4, 0.01 * S0);
    double hV = max(1e-4, 0.01 * sigma);
    double hT = max(1e-6, 0.01 * Expiry);
    double hR = 1e-4;
    unsigned long seed = 5489u;

    // Create payoffs
    auto callPayoff = make_unique<PayOffLookbackCall>();
    auto putPayoff = make_unique<PayOffLookbackPut>();

    // ========== PRIX ET GREEKS POUR S0 ==========
    cout << "\n--- Computing prices and Greeks at S0=" << S0 << " ---" << endl;

    MCResults callRes = MonteCarloPathWithGreeks(
        *callPayoff, Expiry, S0, sigma, r,
        numPaths, numSteps, hS, hV, hT, hR,
        seed, useAntithetic != 0
    );

    MCResults putRes = MonteCarloPathWithGreeks(
        *putPayoff, Expiry, S0, sigma, r,
        numPaths, numSteps, hS, hV, hT, hR,
        seed, useAntithetic != 0
    );

    // Analytic prices for comparison
    double callAnalytic = LookbackFloatingCall(S0, S0, Expiry, sigma, r);
    double putAnalytic = LookbackFloatingPut(S0, S0, Expiry, sigma, r);

    cout << "\n=== CALL LOOKBACK ===" << endl;
    cout << "MC Price:    " << callRes.price << endl;
    cout << "Analytic:    " << callAnalytic << endl;
    cout << "Delta:       " << callRes.delta << endl;
    cout << "Gamma:       " << callRes.gamma << endl;
    cout << "Vega:        " << callRes.vega << endl;
    cout << "Theta:       " << callRes.theta << endl;
    cout << "Rho:         " << callRes.rho << endl;

    cout << "\n=== PUT LOOKBACK ===" << endl;
    cout << "MC Price:    " << putRes.price << endl;
    cout << "Analytic:    " << putAnalytic << endl;
    cout << "Delta:       " << putRes.delta << endl;
    cout << "Gamma:       " << putRes.gamma << endl;
    cout << "Vega:        " << putRes.vega << endl;
    cout << "Theta:       " << putRes.theta << endl;
    cout << "Rho:         " << putRes.rho << endl;

    // ========== EXPORT CSV ==========
    cout << "\nWrite P(S), Delta(S) to CSV? (0=no, 1=yes): ";
    int writeCSV = 0;
    cin >> writeCSV;

    if (writeCSV) {
        double Smin, Smax;
        int nS;
        cout << "Enter Smin Smax nStepsS (e.g. 50 150 21): ";
        cin >> Smin >> Smax >> nS;

        ofstream ofs("price_delta_grid.csv");
        ofs << "S;CallPrice;CallDelta;PutPrice;PutDelta;CallAnalytic;PutAnalytic\n";

        cout << "Computing grid..." << endl;
        for (int i = 0; i < nS; ++i) {
            double S = Smin + (Smax - Smin) * i / static_cast<double>(nS - 1);

            MCResults callGrid = MonteCarloPathWithGreeks(
                *callPayoff, Expiry, S, sigma, r,
                numPaths, numSteps, hS, hV, hT, hR,
                seed, useAntithetic != 0
            );

            MCResults putGrid = MonteCarloPathWithGreeks(
                *putPayoff, Expiry, S, sigma, r,
                numPaths, numSteps, hS, hV, hT, hR,
                seed, useAntithetic != 0
            );

            double callAn = LookbackFloatingCall(S, S, Expiry, sigma, r);
            double putAn = LookbackFloatingPut(S, S, Expiry, sigma, r);

            ofs << S << ";"
                << callGrid.price << ";" << callGrid.delta << ";"
                << putGrid.price << ";" << putGrid.delta << ";"
                << callAn << ";" << putAn << "\n";

            // Progress
            cout << "  " << (i + 1) << "/" << nS << " done\r" << flush;
        }
        ofs.close();
        cout << "\nWrote price_delta_grid.csv" << endl;
    }

    cout << "\nPress Enter to exit...";
    cin.ignore();
    cin.get();

    return 0;
}
