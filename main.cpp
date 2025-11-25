#include <iostream>
#include <memory>
#include <fstream>
#include "PayOffLookback.h"
#include "SimpleMCPath.h"
#include "SimpleMCPathGreeks.h"

using namespace std;

int main()
{
    double Expiry, Spot, Vol, r;
    unsigned long NumberOfPaths, nSteps;
    unsigned long seed = 5489u;
    bool useAntithetic = false;

    cout << "===== LOOKBACK OPTION PRICER (updated) =====\n";

    cout << "\nEnter expiry (T): ";
    cin >> Expiry;

    cout << "Enter spot (S0): ";
    cin >> Spot;

    cout << "Enter vol (sigma): ";
    cin >> Vol;

    cout << "Enter risk-free rate (r): ";
    cin >> r;

    cout << "Enter number of paths: ";
    cin >> NumberOfPaths;

    cout << "Enter number of time steps (nSteps): ";
    cin >> nSteps;

    cout << "Enter RNG seed (unsigned integer, e.g. 5489): ";
    cin >> seed;

    cout << "Use antithetic variates? (0 = no, 1 = yes): ";
    int anti_choice = 0;
    cin >> anti_choice;
    useAntithetic = (anti_choice != 0);

    // Create the payoff objects
    unique_ptr<PayOffLookback<double>> CallPayOff = make_unique<PayOffLookbackCall<double>>();
    unique_ptr<PayOffLookback<double>> PutPayOff = make_unique<PayOffLookbackPut<double>>();

    cout << "\n==== Computing price ====" << endl;

    double callprice = SimpleMonteCarloPath<double>(
        *CallPayOff,
        Expiry, Spot, Vol, r,
        NumberOfPaths, nSteps,
        seed,
        useAntithetic
    );

    double putprice = SimpleMonteCarloPath<double>(
        *PutPayOff,
        Expiry, Spot, Vol, r,
        NumberOfPaths, nSteps,
        seed,
        useAntithetic
    );

    cout << "Call price = " << callprice << endl;
    cout << "Put price = " << putprice << endl;

    cout << "\n==== Computing Greeks (CRN) ====" << endl;


    double hS = std::max(1e-4, 0.01 * Spot);
    double hV = std::max(1e-4, 0.01 * Vol);
    double hT = std::max(1e-6, 0.01 * Expiry);
    double hR = 1e-4;


    cout << "\n==== Greeks for CALL ====" << endl;
    MCResults callRes = MonteCarloPathWithGreeks<double, PayOffLookback<double>>(
        *CallPayOff,
        Expiry, Spot, Vol, r,
        NumberOfPaths, nSteps,
        hS, hV, hT, hR,
        seed,
        useAntithetic
    );


    cout << "Price : " << callRes.price << "\n";
    cout << "Delta : " << callRes.delta << "\n";
    cout << "Gamma : " << callRes.gamma << "\n";
    cout << "Vega : " << callRes.vega << "\n";
    cout << "Theta : " << callRes.theta << "\n";
    cout << "Rho : " << callRes.rho << "\n";


    cout << "\n==== Greeks for PUT ====" << endl;
    MCResults putRes = MonteCarloPathWithGreeks<double, PayOffLookback<double>>(
        *PutPayOff,
        Expiry, Spot, Vol, r,
        NumberOfPaths, nSteps,
        hS, hV, hT, hR,
        seed,
        useAntithetic
    );


    cout << "Price : " << putRes.price << "\n";
    cout << "Delta : " << putRes.delta << "\n";
    cout << "Gamma : " << putRes.gamma << "\n";
    cout << "Vega : " << putRes.vega << "\n";
    cout << "Theta : " << putRes.theta << "\n";
    cout << "Rho : " << putRes.rho << "\n";







    // Exemple : écrire une grille de P(S) et Delta(S) dans un CSV
    cout << "\nWould you like to write P(S) and Delta(S) on a grid to CSV? (0 = no, 1 = yes): ";
    int writeCSV = 0;
    cin >> writeCSV;
    if (writeCSV) {
        double Smin, Smax;
        int nS;
        cout << "Enter Smin Smax nStepsS: ";
        cin >> Smin >> Smax >> nS;
        ofstream ofs("price_delta_grid.csv");

        // Ajout des colonnes pour Call et Put
        ofs << "S;CallPrice;CallDelta;PutPrice;PutDelta\n";

        for (int i = 0; i < nS; ++i) {
            double S = Smin + (Smax - Smin) * i / static_cast<double>(nS - 1);

            // Résultats pour le Call
            MCResults callRes2 = MonteCarloPathWithGreeks<double, PayOffLookback<double>>(
                *CallPayOff,
                Expiry, S, Vol, r,
                NumberOfPaths, nSteps,
                hS, hV, hT, hR,
                seed,
                useAntithetic
            );

            // Résultats pour le Put
            MCResults putRes2 = MonteCarloPathWithGreeks<double, PayOffLookback<double>>(
                *PutPayOff,
                Expiry, S, Vol, r,
                NumberOfPaths, nSteps,
                hS, hV, hT, hR,
                seed,
                useAntithetic
            );

            // Écriture dans le CSV
            ofs << S << ";"
                << callRes2.price << ";" << callRes2.delta << ";"
                << putRes2.price << ";" << putRes2.delta << "\n";
        }

        ofs.close();
        cout << "Wrote price_delta_grid.csv\n";
    }









    return 0;
}