#include "Historico.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>

// ===============================
// Adicionar registro ao histórico
// ===============================
void Historico::adicionarRegistro(const RegistroTreino& registro) {
    registros.push_back(registro);
}

// =====================
// Exibir histórico todo
// =====================
void Historico::exibirHistorico() const {
    if (registros.empty()) {
        std::cout << "\nNenhum treino registrado ainda.\n";
        return;
    }

    std::cout << "\n========== HISTÓRICO DE TREINOS ==========\n";

    for (const auto& r : registros) {
        std::cout << "Data/Hora: " << r.dataHora << "\n";
        std::cout << "Ficha: [" << r.idFicha << "] " << r.nomeFicha << "\n";

        std::cout << "Tempo Total: " << std::fixed << std::setprecision(2)
                  << r.tempoTotal << " min\n";

        std::cout << "Calorias Totais: " << r.caloriasTotal << "\n";
        std::cout << "------------------------------------------\n";
    }

    std::cout << "===========================================\n";
}

// ================================================
// Getter de registros (retorna o vetor REAL)
// ================================================
const std::vector<RegistroTreino>& Historico::getRegistros() const {
    return registros;
}

// ================================================
// Carregar histórico do arquivo
// Formato:
// DATA;ID_FICHA;NOME_FICHA;TEMPO_TOTAL;CALORIAS_TOTAL
// ================================================
void Historico::carregarDeArquivo() {
    std::ifstream arq("historico.txt");

    if (!arq.is_open()) {
        // Sem arquivo ainda — primeiro uso
        return;
    }

    registros.clear();

    std::string linha;
    while (std::getline(arq, linha)) {
        if (linha.empty()) continue;

        std::stringstream ss(linha);
        std::string token;

        RegistroTreino r;

        // DATA E HORA (token 1)
        std::getline(ss, r.dataHora, ';');

        // ID FICHA (token 2)
        std::getline(ss, token, ';');
        r.idFicha = std::stoi(token);

        // Nome ficha (token 3)
        std::getline(ss, r.nomeFicha, ';');

        // Tempo total (token 4)
        std::getline(ss, token, ';');
        r.tempoTotal = std::stod(token);

        // Calorias total (token 5)
        std::getline(ss, token, ';');
        r.caloriasTotal = std::stod(token);

        registros.push_back(r);
    }

    arq.close();
}

// ================================================
// Salvar histórico no arquivo
// ================================================
void Historico::salvarEmArquivo() const {
    std::ofstream arq("historico.txt");

    if (!arq.is_open()) {
        std::cout << "Erro ao salvar histórico!\n";
        return;
    }

    for (const auto& r : registros) {
        arq << r.dataHora << ";"
            << r.idFicha << ";"
            << r.nomeFicha << ";"
            << std::fixed << std::setprecision(2) << r.tempoTotal << ";"
            << r.caloriasTotal << "\n";
    }

    arq.close();
}
