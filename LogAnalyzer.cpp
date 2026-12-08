/*
 * Projekat: CLI Log Analyzer (C++)
 *
 * Cemu sluzi:
 * Alat za brzu analizu i pretragu serverskih log fajlova iz terminala.
 *
 * Sta program radi:
 * 1. Otvara log fajl (podrazumevano server.log ili fajl prosledjen iz terminala).
 * 2. Deli svaku liniju na datum, vreme, nivo ([INFO], [WARNING], [ERROR]) i poruku.
 * 3. Pravi statistiku - broji ukupan broj linija i broj poruka po nivoima.
 * 4. Pretrazuje zadatu rec neosetljivo na velika i mala slova (case-insensitive).
 * 5. Ispisuje izvestaj u konzolu i cuva ga u tekstualni fajl (podrazumevano izvestaj.txt).
 *
 * Struktura fajlova:
 * - LogAnalyzer.cpp : glavni tok programa (main) i obrada CLI argumenata (argc/argv)
 * - LogParser.h     : definicije struktura (LogEntry, Statistika) i potpisi funkcija
 * - LogParser.cpp   : logika za parsiranje, mala slova i ispis izvestaja
 *
 * Pokretanje iz terminala:
 *   LogAnalyzer.exe <ulazni_fajl> <trazena_rec> [izlazni_fajl]
 *   Primer: LogAnalyzer.exe server.log error greske.txt
 *   Pomoc:  LogAnalyzer.exe --help
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "LogParser.h"

int main(int argc, char* argv[])
{
	std::string ulazniFajl = "server.log";
	std::string izlazniFajl = "izvestaj.txt";

	if (argc >= 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h")) {
		std::cout << "Upotreba: LogAnalyzer.exe <ulazni_fajl> <trazena_rec> [izlazni_fajl]\n";
		std::cout << "Primer:   LogAnalyzer.exe server.log error izvestaj.txt\n";
		return 0;
	}

	if (argc >= 2) {
		ulazniFajl = argv[1];
	}
	if (argc >= 4) {
		izlazniFajl = argv[3];
	}

	std::ifstream fajl(ulazniFajl);

	if (!fajl.is_open()) {
		std::cout << "Greska: Ne mogu da nadjem " << ulazniFajl << "!\n";
		return 1;
	}

	std::string linija;
	std::string TrazenaRec;
	Statistika stats;

	if (argc >= 3) {
		TrazenaRec = argv[2];
	}
	else {
		std::cout << "Unesite rec za pretragu:\n";
		std::cin >> TrazenaRec;
	}

	std::string trazenaMala = uMalaSlova(TrazenaRec);
	std::vector<std::string> pronadjeneLinije;

	while (std::getline(fajl, linija)) {
		LogEntry zapis = parsirajLiniju(linija);
		std::cout << zapis.vreme << " | " << zapis.nivo << " | " << zapis.poruka << "\n";
		stats.ukupno++;

		if (zapis.nivo == "[INFO]") {
			stats.info++;
		}
		else if (zapis.nivo == "[WARNING]") {
			stats.warning++;
		}
		else if (zapis.nivo == "[ERROR]") {
			stats.error++;
		}

		if (uMalaSlova(linija).find(trazenaMala) != std::string::npos) {
			pronadjeneLinije.push_back(linija);
		}
	}

	ispisiIzvestaj(std::cout, stats, pronadjeneLinije, TrazenaRec);

	std::ofstream izvestaj(izlazniFajl);
	if (!izvestaj.is_open()) {
		std::cout << "Ne mogu da kreiram " << izlazniFajl << "!\n";
		return 1;
	}

	ispisiIzvestaj(izvestaj, stats, pronadjeneLinije, TrazenaRec);
	std::cout << "\nIzvestaj je uspesno sacuvan u " << izlazniFajl << "!\n";

	return 0;
}