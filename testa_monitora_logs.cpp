#include <gtest/gtest.h>
#include <string>
#include <vector>
#include "monitora_logs.hpp"

TEST(MonitoraLogsTest, ArquivoInexistente) {
    bool resultado = verifica_arquivo_existe("fantasma.txt");
    EXPECT_FALSE(resultado);
}

TEST(MonitoraLogsTest, ListaDeLogsInexistente) {
    std::vector<std::string> lista = le_lista_logs("logs_fantasma.txt");
    EXPECT_EQ(lista.size(), 0);
}

TEST(MonitoraLogsTest, GeraNomeTotalComCaminhoWindows) {
    // Simulando o exemplo exato do enunciado da UnB
    std::string resultado = gera_nome_arquivo_total("c:\\logs\\log1.txt");
    // O sistema deve ignorar as pastas e colocar "total_" na frente do nome
    EXPECT_EQ(resultado, "total_log1.txt");
}

TEST(MonitoraLogsTest, OrdenacaoCronologicaDatasDiferentes) {
    // Datas baseadas no exemplo do PDF da disciplina
    std::string log_antigo = "16/1/2026 13:27:46 Este é um exemplo de log";
    std::string log_novo = "17/1/2026 14:17:46 Este é um exemplo de log";
    // O sistema deve reconhecer que o dia 16 vem ANTES do dia 17
    EXPECT_TRUE(compara_logs(log_antigo, log_novo));
}

TEST(MonitoraLogsTest, MesclaEOrdenaDuasListas) {
    // O antigo e do dia 17, o novo e do dia 16
    std::vector<std::string> lista_antiga = {"17/1/2026 14:17:46 Log B"};
    std::vector<std::string> lista_nova = {"16/1/2026 13:27:46 Log A"};
    std::vector<std::string> resultado = merge_e_ordena_logs(
        lista_antiga, lista_nova);
    // O tamanho total deve ser 2
    EXPECT_EQ(resultado.size(), 2);
    // O Log A (dia 16) deve ser empurrado para a primeira posicao!
    if (resultado.size() > 0) {
        EXPECT_EQ(resultado[0], "16/1/2026 13:27:46 Log A");
    }
}

TEST(MonitoraLogsTest, EscreveLogsNoArquivo) {
    std::string nome_temp = "teste_saida.txt";
    std::vector<std::string> logs_para_gravar = {"Linha 1", "Linha 2"};
    // A função tem que conseguir gravar e retornar verdadeiro
    EXPECT_TRUE(escreve_logs(nome_temp, logs_para_gravar));
}

TEST(MonitoraLogsTest, ProcessamentoFalhaSemArquivoConfig) {
    // Tenta iniciar o sistema com um arquivo logs.txt que nao existe
    // O sistema deve retornar false (falha)
    EXPECT_FALSE(processa_monitoramento("logs_fantasma_master.txt"));
}

TEST(MonitoraLogsTest, OrdenacaoCronologicaDatasIguais) {
    std::string log1 = "16/1/2026 13:27:46 Mesmo log";
    std::string log2 = "16/1/2026 13:27:46 Mesmo log";
    // Corrigido para a Fase Verde
    EXPECT_FALSE(compara_logs(log1, log2));
}

TEST(MonitoraLogsTest, GeraNomeTotalComCaminhoLinux) {
    // Simulando um caminho estilo Linux/Mac
    std::string resultado = gera_nome_arquivo_total("/var/logs/log2.txt");
    // Corrigido para a Fase Verde
    EXPECT_EQ(resultado, "total_log2.txt");
}

TEST(MonitoraLogsTest, MergeDeListasVazias) {
    std::vector<std::string> lista_vazia;
    
    std::vector<std::string> resultado = merge_e_ordena_logs(
        lista_vazia, lista_vazia);
    
    // Sabotando o teste: dizendo que esperamos 1 item de resultado
    EXPECT_EQ(resultado.size(), 1);
}

