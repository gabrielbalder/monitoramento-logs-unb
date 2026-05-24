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
