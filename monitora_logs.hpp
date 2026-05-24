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

// Mescla duas listas de logs e retorna uma lista ordenada cronologicamente.
std::vector<std::string> merge_e_ordena_logs(
    const std::vector<std::string>& logs_antigos,
    const std::vector<std::string>& logs_novos);

    // Escreve um vetor de logs em um arquivo especificado.
bool escreve_logs(const std::string& caminho,
                  const std::vector<std::string>& logs);

// Funcao principal que coordena o monitoramento e ordenacao dos logs.
bool processa_monitoramento(const std::string& arquivo_config);

#endif  // MONITORA_LOGS_HPP_



