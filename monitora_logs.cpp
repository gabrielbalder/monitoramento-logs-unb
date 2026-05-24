#include "monitora_logs.hpp"
#include <fstream>
#include <string>
#include <vector>

/****
 * Função: Verifica existencia de arquivo
 * * Descrição
 * Verifica se um arquivo especificado pelo caminho existe e pode ser aberto.
 * * * Parâmetros
 * caminho - string com o nome ou caminho do arquivo
 * * Valor retornado
 * true se o arquivo existe, false caso contrario
 * * Assertiva de entrada
 * caminho.length() > 0
 * * Assertiva de saída
 * return == true || return == false
 *******/
bool verifica_arquivo_existe(const std::string& caminho) {
    std::ifstream arquivo(caminho.c_str());
    bool existe = arquivo.good();
    arquivo.close();  // Fechando o arquivo
    return existe;
}

/****
 * Função: le_lista_logs
 * Descrição
 * Le um arquivo texto e retorna um vetor com as linhas contidas nele.
 * Parâmetros
 * caminho - string com o caminho do arquivo de configuracao
 * Valor retornado
 * vetor de strings, onde cada elemento e uma linha do arquivo
 * Assertiva de entrada
 * caminho.length() > 0
 * Assertiva de saida
 * return.size() >= 0
 *******/
std::vector<std::string> le_lista_logs(const std::string& caminho) {
    std::vector<std::string> lista;
    std::ifstream arquivo(caminho.c_str());
    if (arquivo.is_open()) {
        std::string linha;
        while (std::getline(arquivo, linha)) {
            lista.push_back(linha);
        }
        arquivo.close();  // Fechando o arquivo apos a leitura
    }
    return lista;
}

/****
 * Função: gera_nome_arquivo_total
 * Descrição
 * Extrai o nome base de um caminho de arquivo e prefixa com "total_".
 * Parâmetros
 * caminho - string com o caminho do arquivo original
 * Valor retornado
 * string com o novo nome do arquivo prefixado com total_
 * Assertiva de entrada
 * caminho.length() > 0
 * Assertiva de saida
 * return.length() > 6
 *******/
std::string gera_nome_arquivo_total(const std::string& caminho) {
    std::string nome_arquivo = caminho;
    // Encontra a ultima barra (suporta tanto Windows \ quanto Linux /)
    size_t pos = caminho.find_last_of("\\/");
    if (pos != std::string::npos) {
        nome_arquivo = caminho.substr(pos + 1);
    }
    return "total_" + nome_arquivo;
}

/****
 * Função: compara_logs
 * Descrição
 * Compara as datas e horas de duas strings de log para ordenacao cronologica.
 * Parâmetros
 * log1 - primeira linha de log
 * log2 - segunda linha de log
 * Valor retornado
 * true se log1 for estritamente mais antigo que log2
 * Assertiva de entrada
 * log1.length() > 0 && log2.length() > 0
 * Assertiva de saida
 * return == true || return == false
 *******/
bool compara_logs(const std::string& log1, const std::string& log2) {
    return false; // Retorno falso forçado para a Fase Vermelha
}



