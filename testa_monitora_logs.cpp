#include "monitora_logs.hpp"
#include <fstream>

/****
 * Função: Verifica existencia de arquivo
 * * Descrição
 * Verifica se um arquivo especificado pelo caminho existe e pode ser aberto no sistema.
 * * * Parâmetros
 * caminho - string com o nome ou caminho do arquivo
 * * Valor retornado
 * true se o arquivo existe e for acessivel, false caso contrario
 * * Assertiva de entrada
 * caminho.length() > 0
 * * Assertiva de saída
 * return == true || return == false
 *******/
bool verifica_arquivo_existe(const std::string& caminho) {
    std::ifstream arquivo(caminho.c_str());
    return arquivo.good();
}