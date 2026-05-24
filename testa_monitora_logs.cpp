#include <gtest/gtest.h>
#include "monitora_logs.hpp"

TEST(MonitoraLogsTest, ArquivoInexistente) {
    bool resultado = verifica_arquivo_existe("fantasma.txt");
    EXPECT_FALSE(resultado);
}
