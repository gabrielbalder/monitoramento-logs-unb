#include "monitora_logs.hpp"
#include <fstream>
#include <string>
#include <vector>
#include <cstdio>
#include <algorithm>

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

// (Lembre-se de adicionar #include <cstdio> lá no topo do arquivo!)

/****
 * Função: compara_logs
 * Descrição
 * Compara as datas de duas strings de log para ordenacao.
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
    int d1 = 0, m1 = 0, y1 = 0, h1 = 0, min1 = 0, s1 = 0;
    int d2 = 0, m2 = 0, y2 = 0, h2 = 0, min2 = 0, s2 = 0;

    // Extrai Dia, Mes, Ano, Hora, Minuto e Segundo do log
    sscanf(log1.c_str(), "%d/%d/%d %d:%d:%d", &d1, &m1, &y1, &h1, &min1, &s1);
    sscanf(log2.c_str(), "%d/%d/%d %d:%d:%d", &d2, &m2, &y2, &h2, &min2, &s2);

    // Comparacao em cascata do maior para o menor
    if (y1 != y2) return y1 < y2;
    if (m1 != m2) return m1 < m2;
    if (d1 != d2) return d1 < d2;
    if (h1 != h2) return h1 < h2;
    if (min1 != min2) return min1 < min2;
    return s1 < s2;
}

/****
 * Função: merge_e_ordena_logs
 * Descrição
 * Junta duas listas de logs e ordena cronologicamente.
 * Parâmetros
 * logs_antigos - vetor com os logs ja existentes
 * logs_novos - vetor com os logs recem lidos
 * Valor retornado
 * vetor unico ordenado
 * Assertiva de entrada
 * true
 * Assertiva de saida
 * return.size() == logs_antigos.size() + logs_novos.size()
 *******/
std::vector<std::string> merge_e_ordena_logs(
    const std::vector<std::string>& logs_antigos,
    const std::vector<std::string>& logs_novos) {
    std::vector<std::string> resultado = logs_antigos;
    // Insere os logs novos no final da lista antiga
    resultado.insert(resultado.end(), logs_novos.begin(), logs_novos.end());
    // Ordena tudo usando a nossa funcao compara_logs
    std::sort(resultado.begin(), resultado.end(), compara_logs);
    return resultado;
}

/****
 * Função: escreve_logs
 * Descrição
 * Grava um vetor de strings em um arquivo de texto.
 * Parâmetros
 * caminho - string com o caminho do arquivo destino
 * logs - vetor contendo as linhas de log
 * Valor retornado
 * true se gravou com sucesso, false caso contrario
 * Assertiva de entrada
 * caminho.length() > 0
 * Assertiva de saida
 * return == true || return == false
 *******/
bool escreve_logs(const std::string& caminho,
                  const std::vector<std::string>& logs) {
    std::ofstream arquivo(caminho.c_str());
    if (!arquivo.is_open()) {
        return false;
    }
    // Grava cada linha do vetor no arquivo, adicionando uma quebra de linha
    for (size_t i = 0; i < logs.size(); ++i) {
        arquivo << logs[i] << "\n";
    }
    arquivo.close();
    return true;
}

/****
 * Função: processa_monitoramento
 * Descrição
 * Coordena a leitura, mesclagem e gravacao de arquivos de log.
 * Parâmetros
 * arquivo_config - caminho do arquivo texto contendo a lista de logs
 * Valor retornado
 * true se executou com sucesso, false se o arquivo config falhar
 * Assertiva de entrada
 * arquivo_config.length() > 0
 * Assertiva de saida
 * return == true || return == false
 *******/
bool processa_monitoramento(const std::string& arquivo_config) {
    // Se o logs.txt nao existir, aborta o sistema
    if (!verifica_arquivo_existe(arquivo_config)) {
        return false;
    }
    std::vector<std::string> arquivos = le_lista_logs(arquivo_config);
    // Percorre cada arquivo listado no logs.txt
    for (size_t i = 0; i < arquivos.size(); ++i) {
        std::string log_atual = arquivos[i];
        std::vector<std::string> logs_novos = le_lista_logs(log_atual);
        std::string nome_total = gera_nome_arquivo_total(log_atual);
        
        std::vector<std::string> logs_antigos;
        // Se o total_logX.txt ja existir, recupera os antigos dele
        if (verifica_arquivo_existe(nome_total)) {
            logs_antigos = le_lista_logs(nome_total);
        }
        // Faz o merge ordenado das duas listas usando nossa funcao ninja
        std::vector<std::string> mesclados = merge_e_ordena_logs(
            logs_antigos, logs_novos);
        // Grava o resultado final ordenado de volta no disco
        escreve_logs(nome_total, mesclados);
    }
    return true;
}




