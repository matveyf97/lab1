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

bool fieldEnded(istream& in){
    int next = in.peek();
    return next == char_traits<char>::eof() || isspace(next);

}

bool readSavedName(istream& in, string& name){
    in >> ws;
    return in.peek() == '"' && (in >> quoted(name)) && fieldEnded(in) && validName(name);
}

bool readFlag(istream& in, int& flag){
    return (in >> flag) && (flag == 0 || flag == 1) && fieldEnded(in);

}

bool loadPipe(istream& in, Pipe& pipe) { 
    int repair; 
    if (!readSavedName(in, pipe.name) || !(in >> pipe.length) || !fieldEnded(in) || !(in >> pipe.diameter) || !fieldEnded(in) || !readFlag(in, repair)) {
        return false; 
    }
    pipe.inRepair = (repair == 1);
    return true;
}

bool loadStation(istream& in, Station& station) {
    if (!readSavedName(in, station.name) || !(in >> station.totalWorkshops) || !fieldEnded(in) || !(in >> station.activeWorkshops) || !fieldEnded(in) || !(in >> station.stationClass) || !fieldEnded(in)) {
        return false;
    }
    return station.totalWorkshops > 0 && station.activeWorkshops >= 0 && station.activeWorkshops <= station.totalWorkshops && station.stationClass > 0;
}

bool loadData(Pipe& pipe, Station& station){ 
    ifstream in ("data.txt");
    if (!in){
        return false;
    }
    Pipe newPipe;
    Station newStation;
    int hasPipe;
    int hasStation;
    if (!readFlag(in, hasPipe) || (hasPipe == 1 && !loadPipe(in, newPipe))) {
        return false;
    }
    if (!readFlag(in, hasStation) || (hasStation == 1 && !loadStation(in, newStation))) {
        return false;
    }
    in >> ws;
    if (!in.eof() || in.bad()) {
        return false;
    }
    if (hasPipe == 1) {
        pipe = newPipe;
    }
    if (hasStation == 1) {
        station = newStation;
    }
    return true;
}
