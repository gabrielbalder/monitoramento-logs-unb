#include <gtest/gtest.h>
#include "monitora_logs.hpp"

TEST(MonitoraLogsTest, ArquivoInexistente) {
    // Passamos um nome de arquivo que claramente não existe
    bool resultado = verifica_arquivo_existe("fantasma.txt");
    
    // Esperamos que a função diga que é FALSO
    EXPECT_FALSE(resultado);
}