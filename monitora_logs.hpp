#ifndef MONITORA_LOGS_HPP_
#define MONITORA_LOGS_HPP_

#include <string>
#include <vector>

// Apenas avisa que existe, termina com ponto e virgula!
bool verifica_arquivo_existe(const std::string& caminho);

std::vector<std::string> le_lista_logs(const std::string& caminho);

// Extrai o nome do arquivo de um caminho e adiciona "total_"
std::string gera_nome_arquivo_total(const std::string& caminho);

// Compara duas linhas de log cronologicamente.
// Retorna true se log1 for mais antigo que log2.
bool compara_logs(const std::string& log1, const std::string& log2);

#endif  // MONITORA_LOGS_HPP_

