#include "LogParser.h"
#include <cctype>
#include <sstream>

std::string uMalaSlova(std::string tekst) {
	for (char& slovo : tekst) {
		slovo = static_cast<char>(std::tolower(static_cast<unsigned char>(slovo)));
	}
	return tekst;
}

LogEntry parsirajLiniju(const std::string& linija) {
	LogEntry zapis;
	std::istringstream ss(linija);

	ss >> zapis.datum >> zapis.vreme >> zapis.nivo;
	std::getline(ss >> std::ws, zapis.poruka);

	return zapis;
}


void ispisiIzvestaj(std::ostream& izlaz, const Statistika& stats, const std::vector<std::string>& pronadjeneLinije, const std::string& trazenaRec) {
	izlaz << "\n--- STATISTIKA ---\n";
	izlaz << "Ukupno linija: " << stats.ukupno << "\n";
	izlaz << "Ukupno Info: " << stats.info << "\n";
	izlaz << "Ukupno Warning: " << stats.warning << "\n";
	izlaz << "Ukupno Error: " << stats.error << "\n";

	if (pronadjeneLinije.empty()) {
		izlaz << "\nNema rezultata za: " << trazenaRec << "\n";
	}
	else {
		izlaz << "\n--- PRONADJENE LINIJE (" << pronadjeneLinije.size() << ") ---\n";

		for (const std::string& red : pronadjeneLinije) {
			izlaz << red << "\n";
		}
	}

}