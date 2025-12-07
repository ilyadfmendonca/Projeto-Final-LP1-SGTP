#include "Sistema.h"
#include "Cardio.h"
#include "Forca.h"
#include "Utils.h"
#include "Exercicio.h"
#include "Ficha.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <sstream>

Sistema::Sistema() {
    carregarDados();
}

Sistema::~Sistema() {
    salvarDados();

    // Liberar memória dos ponteiros
    for (auto* e : exercicios)
        delete e;

    for (auto* f : fichas)
        delete f;
}

// -------------------------------------------------------------
// CARREGAR DADOS
// -------------------------------------------------------------
void Sistema::carregarDados() {
    // ------------ CARREGAR EXERCICIOS ------------
    std::ifstream arq("exercicios.txt");
    if (arq.is_open()) {
        std::string linha;

        while (std::getline(arq, linha)) {
            if (linha.empty()) continue;

            std::stringstream ss(linha);
            std::string token;

            std::getline(ss, token, ';');
            int tipo = std::stoi(token);

            // CARDIO -----------------------------------
            if (tipo == 1) {
                std::getline(ss, token, ';'); int id = std::stoi(token);
                std::string nome; std::getline(ss, nome, ';');
                std::getline(ss, token, ';'); double dur = std::stod(token);
                std::getline(ss, token, ';'); double cal = std::stod(token);
                std::getline(ss, token, ';'); int status = std::stoi(token);

                Cardio* c = new Cardio(id, nome, status == 1, dur, cal);
                exercicios.push_back(c);
            }

            // FORÇA -------------------------------------
            else if (tipo == 2) {
                std::getline(ss, token, ';'); int id = std::stoi(token);
                std::string nome; std::getline(ss, nome, ';');
                std::getline(ss, token, ';'); double carga = std::stod(token);
                std::getline(ss, token, ';'); int series = std::stoi(token);
                std::getline(ss, token, ';'); int repet = std::stoi(token);
                std::getline(ss, token, ';'); double descanso = std::stod(token);
                std::getline(ss, token, ';'); int status = std::stoi(token);

                Forca* f = new Forca(id, nome, status == 1, carga, series, repet, descanso);
                exercicios.push_back(f);
            }
        }

        arq.close();
    }

    // ------------ CARREGAR FICHAS ------------
    std::ifstream arq2("fichas.txt");
    if (arq2.is_open()) {
        std::string linha;

        while (std::getline(arq2, linha)) {
            if (linha.empty()) continue;

            std::stringstream ss(linha);
            std::string token;

            std::getline(ss, token, ';');
            int idFicha = std::stoi(token);

            std::string nomeFicha;
            std::getline(ss, nomeFicha, ';');

            std::getline(ss, token, ';');
            int total = std::stoi(token);

            Ficha* nova = new Ficha(idFicha, nomeFicha);

            for (int i = 0; i < total; i++) {
                std::getline(ss, token, ';');
                int idEx = std::stoi(token);

                Exercicio* e = buscarExercicioPorId(idEx);
                if (e != nullptr)
                    nova->adicionarExercicio(e);
            }

            fichas.push_back(nova);
        }

        arq2.close();
    }

    // Carregar histórico
    historico.carregarDeArquivo();
}

// -------------------------------------------------------------
// SALVAR DADOS
// -------------------------------------------------------------
void Sistema::salvarDados() {
    // Salvar exercícios
    std::ofstream arq("exercicios.txt");
    for (auto* e : exercicios) {
        int tipo = e->getTipo(); // 1 = Cardio, 2 = Força
        arq << tipo << ";"
            << e->getId() << ";"
            << e->getNome() << ";";

        if (tipo == 1) {
            Cardio* c = dynamic_cast<Cardio*>(e);
            arq << c->getDuracao() << ";"
                << c->getCaloriasPorMinuto() << ";"
                << (e->isAtivo() ? 1 : 0) << "\n";
        }
        else {
            Forca* f = dynamic_cast<Forca*>(e);
            arq << f->getCarga() << ";"
                << f->getSeries() << ";"
                << f->getRepeticoes() << ";"
                << f->getTempoDescanso() << ";"
                << (e->isAtivo() ? 1 : 0) << "\n";
        }
    }
    arq.close();

    // Salvar fichas
    std::ofstream arq2("fichas.txt");
    for (auto* f : fichas) {
        arq2 << f->getId() << ";"
             << f->getNome() << ";"
             << f->getExercicios().size() << ";";

        for (auto* e : f->getExercicios())
            arq2 << e->getId() << ";";

        arq2 << "\n";
    }
    arq2.close();

    historico.salvarEmArquivo();
}

// -------------------------------------------------------------
// BUSCAR EXERCÍCIO POR ID
// -------------------------------------------------------------
Exercicio* Sistema::buscarExercicioPorId(int id) {
    for (auto* e : exercicios)
        if (e->getId() == id)
            return e;
    return nullptr;
}

// -------------------------------------------------------------
// BUSCAR FICHA POR ID
// -------------------------------------------------------------
Ficha* Sistema::buscarFichaPorId(int id) {
    for (auto* f : fichas)
        if (f->getId() == id)
            return f;
    return nullptr;
}

// -------------------------------------------------------------
// CADASTRAR EXERCÍCIO
// -------------------------------------------------------------
void Sistema::cadastrarExercicio() {
    std::cout << "\n--- Cadastro de Exercício ---\n";
    std::cout << "1 - Cardio\n2 - Força\nEscolha: ";

    int op;
    std::cin >> op;

    std::string nome;
    std::cout << "Nome: ";
    std::cin.ignore();
    std::getline(std::cin, nome);

    if (op == 1) {
        double dur, cal;
        std::cout << "Duração (min): ";
        std::cin >> dur;
        std::cout << "Calorias por minuto: ";
        std::cin >> cal;

        exercicios.push_back(new Cardio(nome, dur, cal));
    }
    else if (op == 2) {
        double carga, descanso;
        int series, repet;

        std::cout << "Carga: ";
        std::cin >> carga;
        std::cout << "Séries: ";
        std::cin >> series;
        std::cout << "Repetições: ";
        std::cin >> repet;
        std::cout << "Descanso (min): ";
        std::cin >> descanso;

        exercicios.push_back(new Forca(nome, carga, series, repet, descanso));
    }

    std::cout << "Exercício cadastrado com sucesso!\n";
}

// -------------------------------------------------------------
// LISTAR EXERCÍCIOS
// -------------------------------------------------------------
void Sistema::listarExercicios() {
    std::cout << "\n--- Lista de Exercícios Ativos ---\n";

    for (auto* e : exercicios) {
        if (!e->isAtivo()) continue;

        e->exibirDetalhes();
        std::cout << "------------------------------\n";
    }
}

// -------------------------------------------------------------
// EXCLUIR (DESATIVAR) EXERCÍCIO - 
// -------------------------------------------------------------
void Sistema::excluirExercicio() {
    int id;
    std::cout << "ID do exercício a desativar: ";
    std::cin >> id;

    Exercicio* e = buscarExercicioPorId(id);
    if (e == nullptr) {
        std::cout << "Exercício não encontrado!\n";
        return;
    }

    e->desativar(); 
    std::cout << "Exercício desativado.\n";
}

// -------------------------------------------------------------
// CRIAR FICHA
// -------------------------------------------------------------
void Sistema::criarFicha() {
    std::cout << "\n--- Criar Ficha ---\n";

    std::string nome;
    std::cout << "Nome da ficha: ";
    std::cin.ignore();
    std::getline(std::cin, nome);

    Ficha* f = new Ficha(nome);
    fichas.push_back(f);

    std::cout << "Ficha criada com ID " << f->getId() << "!\n";
}

// -------------------------------------------------------------
// ADICIONAR EXERCÍCIO À FICHA
// -------------------------------------------------------------
void Sistema::adicionarExercicioFicha() {
    int idFicha;
    std::cout << "ID da ficha: ";
    std::cin >> idFicha;

    Ficha* f = buscarFichaPorId(idFicha);
    if (!f) {
        std::cout << "Ficha não encontrada!\n";
        return;
    }

    listarExercicios();

    int idEx;
    std::cout << "ID do exercício a adicionar: ";
    std::cin >> idEx;

    Exercicio* e = buscarExercicioPorId(idEx);
    if (!e || !e->isAtivo()) {
        std::cout << "Exercício inválido!\n";
        return;
    }

    f->adicionarExercicio(e);
    std::cout << "Exercício adicionado!\n";
}

// -------------------------------------------------------------
// LISTAR FICHAS
// -------------------------------------------------------------
void Sistema::listarFichas() {
    std::cout << "\n--- Fichas ---\n";

    for (auto* f : fichas)
        f->exibirFicha();
}

// -------------------------------------------------------------
// REGISTRAR TREINO
// -------------------------------------------------------------
void Sistema::registrarTreino() {
    std::cout << "\n--- Registrar Treino ---\n";

    listarFichas();

    int id;
    std::cout << "ID da ficha: ";
    std::cin >> id;

    Ficha* f = buscarFichaPorId(id);
    if (!f) {
        std::cout << "Ficha não encontrada!\n";
        return;
    }

    double tempo = f->calcularTempoTotal();
    double calorias = f->calcularCaloriasTotais();

    RegistroTreino r;
    r.dataHora = getDataHoraAtual();
    r.idFicha = f->getId();
    r.nomeFicha = f->getNome();
    r.tempoTotal = tempo;
    r.caloriasTotal = calorias;

    historico.adicionarRegistro(r);

    std::cout << "Treino registrado!\n";
}

// -------------------------------------------------------------
// EXIBIR HISTÓRICO
// -------------------------------------------------------------
void Sistema::exibirHistorico() {
    historico.exibirHistorico();
}
