#pragma once

#include <string>
#include <vector>
#include <ostream>

struct LogEntry {
	std::string datum;
	std::string vreme;
	std::string nivo;
	std::string poruka;
};

struct Statistika {
	int ukupno = 0;
	int info = 0;
	int warning = 0;
	int error = 0;
};

std::string uMalaSlova(std::string tekst);
LogEntry parsirajLiniju(const std::string& linija);
void ispisiIzvestaj(std::ostream& izlaz, const Statistika& stats, const std::vector<std::string>& pronadjeneLinije, const std::string& trazenaRec);

