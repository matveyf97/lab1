#pragma once 
#include "pipe.hpp"
#include "station.hpp"

bool saveData(const Pipe& pipe, const Station& station);

bool loadData(Pipe& pipe, Station& station);

