#include "Forca.h"
#include <iostream>

// Construtor para novos cadastros
Forca::Forca(std::string nome, double carga, int series, int repeticoes, int tempoDescanso)
    : Exercicio(nome)
{
    this->carga = carga;
    this->series = series;
    this->repeticoes = repeticoes;
    this->tempoDescanso = tempoDescanso;
}

// Construtor para leitura de arquivo
Forca::Forca(int id, std::string nome, bool ativo, double carga, int series, int repeticoes, int tempoDescanso)
    : Exercicio(id, nome, ativo)
{
    this->carga = carga;
    this->series = series;
    this->repeticoes = repeticoes;
    this->tempoDescanso = tempoDescanso;
}

// Exibir detalhes do exercício
void Forca::exibirDetalhes() const {
    std::cout << "=== Exercício de Força ===\n";
    std::cout << "ID: " << id << "\n";
    std::cout << "Nome: " << nome << "\n";
    std::cout << "Carga: " << carga << " kg\n";
    std::cout << "Séries: " << series << "\n";
    std::cout << "Repetições por série: " << repeticoes << "\n";
    std::cout << "Descanso entre séries: " << tempoDescanso << " s\n";

    std::cout << "Tempo estimado: " << calcularTempoEstimado() << " min\n";
    std::cout << "Calorias estimadas: " << calcularCaloriasGastas() << "\n";
    std::cout << "Status: " << (ativo ? "Ativo" : "Inativo") << "\n";
    std::cout << "==========================\n";
}

// Calcular tempo estimado (em minutos)
// Fórmula típica:
//   tempoPorSerie = (repetições * 3 segundos por repetição)
//   tempoDescanso entre séries
//   total = séries * (tempoPorSerie + descanso)
double Forca::calcularTempoEstimado() const {
    double tempoPorSerie = repeticoes * 3; // segundos de execução
    double tempoTotalSegundos = series * (tempoPorSerie + tempoDescanso);
    return tempoTotalSegundos / 60.0; // converter para minutos
}

// Calcular calorias gastas
// Fórmula simples utilizada no projeto:
//   calorias = séries * repeticoes * (carga * 0.1)
double Forca::calcularCaloriasGastas() const {
    return series * repeticoes * (carga * 0.1);
}

// Retornar tipo do exercício (2 = Força)
int Forca::getTipo() const {
    return 2;
}

// Getters
double Forca::getCarga() const { 
    return carga;
}

int Forca::getSeries() const { 
    return series;
}

int Forca::getRepeticoes() const { 
    return repeticoes;
}

int Forca::getTempoDescanso() const { 
    return tempoDescanso;
}