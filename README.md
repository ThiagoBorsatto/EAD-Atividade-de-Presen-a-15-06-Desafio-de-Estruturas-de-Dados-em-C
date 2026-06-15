# Desafio: Mini Sistema de Ranking de Jogadores

**Nome do aluno:** [Seu Nome Aqui]  
**Data:** 15/06/2026  

## Descrição do desafio
Sistema em linguagem C para gerenciar o ranking de até 20 jogadores. O programa foi desenvolvido como atividade de validação de presença na disciplina de Estruturas de Dados. Ele utiliza um vetor de `structs` para manter os registros na memória e um menu interativo baseado em `switch/case` para executar operações CRUD e de manipulação. 

**Funcionalidades incluídas:**
- ✅ Cadastro de jogadores (com validação de ID duplicado - **Bônus**)
- ✅ Listagem geral
- ✅ Busca por ID
- ✅ Ordenação decrescente por pontuação (Algoritmo Bubble Sort)
- ✅ Exibição do campeão (Maior pontuação)
- ✅ **Extras Opcionais Implementados**: Salvamento e carregamento automático em arquivo `.txt`, proteção contra IDs repetidos e exibição da média de pontuação com lista de quem está acima da média.

## Como compilar
Para compilar o código fonte, certifique-se de ter um compilador C (como o GCC) instalado em sua máquina. Abra o terminal na mesma pasta onde está o arquivo `main.c` e digite o comando abaixo:

```bash
gcc main.c -o ranking