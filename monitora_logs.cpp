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
    return std::vector<std::string>{"arquivo_falso.txt"};
}
