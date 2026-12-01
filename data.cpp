#include "data.hpp"
#include "utils.hpp"
#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <limits>

using namespace std;

void savePipe(ostream& out, const Pipe& pipe){
    out << quoted(pipe.name) << '\n' << pipe.length << ' ' << pipe.diameter << ' ' << pipe.inRepair << '\n';
}

void saveStation(ostream& out, const Station& station){
    out << quoted(station.name) << '\n' << station.totalWorkshops << ' ' << station.activeWorkshops << ' ' << station.stationClass << '\n';

}

bool saveData(const Pipe& pipe, const Station& station){
    ofstream out("data.txt");
    if (!out){
        return false;
    }
    out << setprecision(numeric_limits<double>::max_digits10);
    out << !pipe.name.empty() << '\n';
    if (!pipe.name.empty()){
        savePipe(out, pipe);
    }
    out << !station.name.empty() << '\n';
    if (!station.name.empty()){
        saveStation(out, station);
    }
    out.close();
    return static_cast<bool>(out);
}



