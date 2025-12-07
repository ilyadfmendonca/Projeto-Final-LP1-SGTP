#include "Ficha.h"
#include <iostream>
#include <iomanip>

int Ficha::proximoId = 1;

// Construtor para novos cadastros
Ficha::Ficha(std::string nome) {
    this->nome = nome;
    this->id = proximoId++;
}

// Construtor para leitura de arquivo
Ficha::Ficha(int id, std::string nome) {
    this->id = id;
    this->nome = nome;

    // Atualiza contador estático para evitar colisões
    if (id >= proximoId)
        proximoId = id + 1;
}

// Destrutor (não deletar exercícios, apenas limpar vector)
Ficha::~Ficha() {
    exercicios.clear(); 
}

// Adicionar exercício à ficha
void Ficha::adicionarExercicio(Exercicio* exercicio) {
    if (exercicio != nullptr) {
        exercicios.push_back(exercicio);
    }
}

// Exibir ficha completa com exercícios e totais
void Ficha::exibirFicha() const {
    std::cout << "========== Ficha ==========\n";
    std::cout << "ID: " << id << "\n";
    std::cout << "Nome: " << nome << "\n";
    std::cout << "Total de Exercícios: " << exercicios.size() << "\n\n";

    for (const auto& ex : exercicios) {
        ex->exibirDetalhes();
        std::cout << "\n";
    }

    std::cout << "---- Totais ----\n";
    std::cout << "Tempo total: " << std::fixed << std::setprecision(2)
              << calcularTempoTotal() << " min\n";
    std::cout << "Calorias totais: " << calcularCaloriasTotais() << "\n";
    std::cout << "===========================\n";
}

// Calcular tempo total da ficha
double Ficha::calcularTempoTotal() const {
    double total = 0.0;

    for (const auto& ex : exercicios) {
        total += ex->calcularTempoEstimado(); // polimorfismo
    }

    return total;
}

// Calcular calorias totais da ficha
double Ficha::calcularCaloriasTotais() const {
    double total = 0.0;

    for (const auto& ex : exercicios) {
        total += ex->calcularCaloriasGastas(); // polimorfismo
    }

    return total;
}

// Getters
int Ficha::getId() const { 
    return id;
}

std::string Ficha::getNome() const { 
    return nome;
}

const std::vector<Exercicio*>& Ficha::getExercicios() const {
    return exercicios;
}

// Atualizar próximo ID
void Ficha::atualizarProximoId(int maiorId) {
    if (maiorId >= proximoId)
        proximoId = maiorId + 1;
}
