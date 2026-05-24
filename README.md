# 📊 Sistema de Monitoramento de Logs (Trabalho 2)

![C++](https://img.shields.io/badge/C++14-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Google Test](https://img.shields.io/badge/Google_Test-008000?style=for-the-badge&logo=testing-library&logoColor=white)
![Lint](https://img.shields.io/badge/cpplint-passing-brightgreen?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Concluído-blue?style=for-the-badge)

> **Universidade de Brasília (UnB)** > **Autor:** Gabriel Balder  

Este repositório contém a implementação do Trabalho 2 da disciplina, focado na construção de um Sistema de Monitoramento de Logs em C++. O projeto foi inteiramente desenvolvido utilizando a metodologia **TDD (Test-Driven Development)**, garantindo alta confiabilidade, cobertura de código e padronização rigorosa de estilo.

---

## 🎯 Visão Geral do Sistema

O sistema é responsável por consolidar arquivos de log distribuídos. Ele lê um arquivo de configuração mestre (ex: `logs.txt`), varre os arquivos de log individuais listados nele e gera arquivos consolidados (com o prefixo `total_`). 

A principal inteligência do sistema reside no **merge ordenado**: ao consolidar logs novos com os já existentes, o sistema realiza o parsing das datas e organiza todas as linhas em ordem estritamente cronológica (`DD/MM/YYYY HH:MM:SS`), independentemente da ordem original.

### ✨ Principais Funcionalidades
* **Processamento em Cascata:** Leitura automatizada baseada em arquivos de configuração.
* **Ordenação Cronológica:** Algoritmo de ordenação de datas extraídas via expressões regulares nativas (`sscanf`).
* **Cross-Platform Pathing:** Suporte nativo para extração de nomes de arquivos tanto em padrões Windows (`\`) quanto Linux/macOS (`/`).
* **Resiliência a Falhas:** Tratamento robusto para arquivos inexistentes ou listas de log vazias.

---

## 🛠️ Arquitetura e TDD

O projeto foi construído em ciclos estritos de TDD (Red, Green, Refactor), resultando em um histórico de controle de versão rico com **mais de 30 commits** documentando cada etapa evolutiva do software.

As engrenagens do sistema foram divididas em módulos testáveis:
1. `verifica_arquivo_existe`: Validação de I/O de arquivos.
2. `le_lista_logs`: Extração de dados de arquivos físicos para a memória.
3. `gera_nome_arquivo_total`: Manipulação de strings e caminhos de diretório.
4. `compara_logs`: Parsing de timestamps e lógica de ordenação.
5. `merge_e_ordena_logs`: Mesclagem segura e ordenação de vetores em memória.
6. `escreve_logs`: Persistência de dados I/O.
7. `processa_monitoramento`: A máquina de estados principal que orquestra os módulos acima.

A conformidade com o **Google C++ Style Guide** foi garantida rigorosamente em cada ciclo de refatoração através da ferramenta `cpplint`.

---

## 🚀 Como Executar

O projeto utiliza um `Makefile` configurado para automatizar todo o processo de build, testes e validação.

### 1. Executar a Suíte de Testes (Google Test)
Para compilar o projeto e rodar todos os cenários de teste mapeados na Tabela de Decisão:
```bash
make test