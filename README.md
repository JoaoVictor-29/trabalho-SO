# Controle de Movimentação de Robôs em Hospital

## Sobre o projeto

Este projeto foi desenvolvido como atividade prática da disciplina de Sistemas Operacionais, com o objetivo de estudar programação concorrente e mecanismos de sincronização de threads utilizando a linguagem C e a biblioteca POSIX Threads (Pthreads).

O programa simula a movimentação de robôs autônomos responsáveis pelo transporte de medicamentos, materiais hospitalares e amostras laboratoriais entre diferentes setores de um hospital.

Durante o deslocamento, os robôs precisam atravessar um corredor estreito que possui capacidade limitada e permite a circulação em apenas um sentido por vez. O desafio consiste em controlar o acesso a esse corredor, garantindo que os robôs possam realizar suas travessias de maneira segura e organizada, sem conflitos ou esperas indefinidas.

**Status do projeto:** em desenvolvimento.

## Objetivos

- Compreender a criação e o gerenciamento de threads.
- Trabalhar com recursos compartilhados em ambientes concorrentes.
- Implementar mecanismos de exclusão mútua.
- Utilizar mutex, semáforos e variáveis de condição.
- Prevenir condições de corrida (race conditions).
- Evitar bloqueios permanentes (deadlocks).
- Prevenir a espera indefinida de threads (starvation).
- Garantir a utilização segura e eficiente de um recurso compartilhado.

## Regras de funcionamento

O corredor possui duas extremidades, denominadas A e B. Cada robô recebe aleatoriamente um sentido de deslocamento: A → B ou B → A.

O sistema deverá respeitar as seguintes regras:

- O corredor comporta, no máximo, três robôs simultaneamente.
- Robôs que circulam no mesmo sentido podem compartilhar o corredor.
- Robôs em sentidos contrários não podem ocupar o corredor simultaneamente.
- O sentido de circulação somente pode ser alterado quando o corredor estiver vazio.
- Caso existam robôs aguardando no sentido contrário, deverá ocorrer a alternância após a liberação do corredor.
- Nenhum robô poderá permanecer aguardando indefinidamente.

## Aplicações

Embora o programa utilize um ambiente hospitalar como cenário, os conceitos empregados podem ser aplicados em diferentes situações que envolvem o compartilhamento de recursos limitados, como:

- Controle de veículos em pontes e vias estreitas.
- Movimentação de robôs em centros de distribuição.
- Automação industrial.
- Controle de acesso a equipamentos compartilhados.
- Sistemas de transporte automatizados.
- Gerenciamento de tarefas concorrentes.

O programa possui finalidade acadêmica e simula o comportamento desses sistemas, não sendo destinado ao controle de equipamentos hospitalares reais.

## Tecnologias utilizadas

- Linguagem C
- POSIX Threads (Pthreads)
- Mutex
- Semáforos POSIX
- Variáveis de condição
- GCC
- GNU Make
- Valgrind
- Linux Ubuntu
- Visual Studio Code

## Estrutura do projeto

```text
TrabalhoSO/
├── include/
│   ├── corredor.h
│   └── robo.h
├── src/
│   ├── corredor.c
│   ├── main.c
│   └── robo.c
├── makefile
└── README.md
```

| Arquivo | Descrição |
|---|---|
| `main.c` | Inicialização do programa, criação e gerenciamento das threads. |
| `robo.h` | Definição das estruturas e declaração das funções relacionadas aos robôs. |
| `robo.c` | Implementação do comportamento individual dos robôs. |
| `corredor.h` | Definição das estruturas e declaração das funções relacionadas ao corredor. |
| `corredor.c` | Implementação do controle de acesso e dos mecanismos de sincronização. |
| `makefile` | Automatização da compilação e execução do programa. |
| `README.md` | Documentação do projeto. |

## Funcionamento do programa

Cada robô é representado por uma thread independente e possui um identificador único, um sentido de deslocamento e intervalos de tempo para chegada e travessia.

O ciclo de execução previsto para cada robô é:

```text
Criação do robô
       |
       v
Aguardar chegada
       |
       v
Solicitar acesso ao corredor
       |
       v
Aguardar autorização
       |
       v
Entrar no corredor
       |
       v
Realizar travessia
       |
       v
Sair do corredor
       |
       v
Liberar acesso
       |
       v
Finalizar thread
```

A thread principal é responsável pela inicialização do programa, criação dos robôs e espera pela finalização de todas as threads.

Como as threads são executadas concorrentemente, a ordem de criação, execução e finalização dos robôs não precisa ser a mesma. Essa ordem depende do escalonamento realizado pelo sistema operacional.

## Estruturas de dados

### Robo

Armazena as informações individuais de cada robô.

| Atributo | Descrição |
|---|---|
| `id` | Identificador único do robô. |
| `sentido` | Sentido de deslocamento. |
| `tempoChegada` | Intervalo até solicitar acesso ao corredor. |
| `tempoTravessia` | Duração da travessia. |

### Corredor

Armazena as informações compartilhadas entre os robôs.

| Atributo | Descrição |
|---|---|
| `quantidadeDentro` | Quantidade de robôs presentes no corredor. |
| `sentidoAtual` | Sentido autorizado de circulação. |
| `esperandoA` | Quantidade de robôs aguardando no lado A. |
| `esperandoB` | Quantidade de robôs aguardando no lado B. |

A estrutura do corredor será ampliada durante o desenvolvimento para incluir os mecanismos necessários à sincronização das threads.

## Funções do programa

| Função | Responsabilidade |
|---|---|
| `criarRobo()` | Inicializar os dados individuais do robô. |
| `executarRobo()` | Gerenciar o ciclo de execução da thread. |
| `aguardarEntrada()` | Simular o intervalo de chegada ao corredor. |
| `solicitarAcesso()` | Solicitar autorização para utilizar o corredor. |
| `entrarCorredor()` | Registrar a entrada do robô. |
| `moverRobo()` | Simular o deslocamento do robô. |
| `sairCorredor()` | Registrar a saída do robô. |
| `liberarAcesso()` | Liberar os recursos de sincronização. |
| `exibirEstado()` | Apresentar a situação atual do corredor. |
| `finalizarRobo()` | Encerrar a execução da thread. |

## Mecanismos de sincronização

A solução final deverá combinar diferentes mecanismos de sincronização para garantir o funcionamento correto do corredor.

### Mutex

Responsável por proteger o acesso às informações compartilhadas, impedindo que múltiplas threads modifiquem simultaneamente os dados do corredor de maneira incorreta.

### Semáforos

Utilizados para auxiliar no controle da disponibilidade de recursos, respeitando a capacidade máxima do corredor.

### Variáveis de condição

Permitem que os robôs aguardem mudanças no estado do corredor sem consumir processamento desnecessariamente durante a espera.

### Prevenção de condições de corrida

As operações sobre os dados compartilhados deverão ser protegidas para evitar inconsistências causadas pela execução concorrente das threads.

### Prevenção de deadlock

A aquisição e a liberação dos recursos de sincronização deverão seguir uma lógica que evite situações de bloqueio permanente entre as threads.

### Prevenção de starvation

O controle de circulação deverá considerar os robôs que estão aguardando em ambos os lados, evitando que um sentido monopolize o corredor ou que determinado robô seja ignorado indefinidamente.

## Pré-requisitos

Para compilar e executar o projeto, recomenda-se utilizar o Linux Ubuntu com as ferramentas GCC, Make e Valgrind instaladas.

Para instalar as dependências:

```bash
sudo apt update
sudo apt install build-essential valgrind
```

Para verificar as instalações:

```bash
gcc --version
make --version
valgrind --version
```

## Compilação

Na pasta raiz do projeto, execute:

```bash
gcc -Wall -Wextra -g -pthread -Iinclude src/*.c -o corredor
```

| Parâmetro | Descrição |
|---|---|
| `-Wall` | Habilita avisos do compilador. |
| `-Wextra` | Habilita avisos adicionais. |
| `-g` | Inclui informações para depuração. |
| `-pthread` | Habilita o suporte à biblioteca POSIX Threads. |
| `-Iinclude` | Indica o diretório dos arquivos de cabeçalho. |
| `src/*.c` | Seleciona os arquivos-fonte do projeto. |
| `-o corredor` | Define o nome do executável. |

## Execução

Na versão atual, a quantidade de robôs é definida no código-fonte.

```bash
./corredor
```

Na versão final, o programa receberá a quantidade de robôs como argumento pelo terminal.

```bash
./corredor 16
```

Também será possível realizar a compilação e a execução por meio das regras do `makefile`, após sua implementação.

## Testes

Os testes são realizados durante o desenvolvimento para verificar o comportamento das threads, a integridade dos dados compartilhados e o cumprimento das regras de circulação.

### Testes de quantidade de robôs

O programa deverá suportar as seguintes quantidades de robôs:

| Teste | Quantidade de robôs | Situação |
|---|---:|---|
| 01 | 16 | Criação e finalização das threads verificadas |
| 02 | 32 | Pendente |
| 03 | 64 | Pendente |
| 04 | 128 | Pendente |
| 05 | 512 | Pendente |
| 06 | 1024 | Pendente |

Após a implementação do recebimento de argumentos pelo terminal, os testes poderão ser executados utilizando os seguintes comandos:

```bash
./corredor 16
./corredor 32
./corredor 64
./corredor 128
./corredor 512
./corredor 1024
```

### Testes funcionais

| Cenário | Resultado esperado |
|---|---|
| Corredor vazio | Permitir a entrada de um robô autorizado. |
| Corredor parcialmente ocupado | Permitir a entrada de robôs compatíveis com o sentido autorizado. |
| Corredor lotado | Impedir novas entradas até a liberação de espaço. |
| Robôs em sentidos opostos | Impedir a ocupação simultânea. |
| Robôs aguardando no sentido contrário | Realizar a alternância quando o corredor estiver vazio. |
| Chegada contínua de robôs | Impedir a monopolização do corredor. |
| Todos os robôs finalizados | Encerrar o programa corretamente. |
| Falha na criação de uma thread | Tratar o erro e aguardar as threads criadas com sucesso. |

### Testes de concorrência

Os testes de concorrência deverão verificar:

- Respeito à capacidade máxima do corredor.
- Ausência de circulação simultânea em sentidos contrários.
- Integridade das variáveis compartilhadas.
- Ausência de condições de corrida.
- Ausência de deadlocks.
- Atendimento dos robôs que aguardam acesso.
- Finalização de todas as threads.

### Testes com Valgrind

O Valgrind será utilizado para identificar possíveis problemas relacionados ao gerenciamento de memória.

Na versão atual:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./corredor
```

Na versão final:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./corredor 32
```

### Testes com Helgrind

O Helgrind, ferramenta integrante do Valgrind, será utilizado para auxiliar na identificação de condições de corrida e problemas relacionados à sincronização.

```bash
valgrind --tool=helgrind ./corredor
```

Após a implementação dos argumentos:

```bash
valgrind --tool=helgrind ./corredor 32
```

Essas ferramentas auxiliam na identificação de erros, mas não substituem a análise da lógica de sincronização.

## Exemplo de saída esperada

```text
=========================================
Sistema de controle do corredor
=========================================

Robo 1 aguardando autorizacao -- A -> B
Robo 2 aguardando autorizacao -- A -> B
Robo 3 aguardando autorizacao -- A -> B

Robo 1 entrou no corredor -- A -> B
Robo 2 entrou no corredor -- A -> B
Robo 3 entrou no corredor -- A -> B

Robos no corredor: 3/3

Robo 4 aguardando autorizacao -- B -> A
Robo 5 aguardando autorizacao -- B -> A

Robo 1 saiu do corredor
Robo 2 saiu do corredor
Robo 3 saiu do corredor

[SISTEMA] Corredor liberado
[SISTEMA] Alteracao do sentido de circulacao

Robo 4 entrou no corredor -- B -> A
Robo 5 entrou no corredor -- B -> A

...
```

A saída representa um exemplo do comportamento esperado na versão final. A ordem das mensagens poderá variar entre as execuções devido ao escalonamento das threads e aos intervalos aleatórios.

## Etapas de desenvolvimento

- [x] Organização dos arquivos do projeto.
- [x] Definição das estruturas de dados.
- [x] Criação e gerenciamento das threads.
- [x] Sorteio do sentido de deslocamento.
- [ ] Implementação dos tempos aleatórios.
- [ ] Recebimento de argumentos pelo terminal.
- [ ] Alocação dinâmica de memória.
- [ ] Implementação de mutex.
- [ ] Implementação de semáforos.
- [ ] Implementação de variáveis de condição.
- [ ] Controle da capacidade do corredor.
- [ ] Controle do sentido de circulação.
- [ ] Prevenção de starvation.
- [ ] Exibição do estado do corredor.
- [ ] Configuração do Makefile.
- [ ] Testes com Valgrind e Helgrind.
- [ ] Validação de todos os cenários de execução.

## Referências de estudo

- [POSIX Threads — Linux Manual Pages](https://man7.org/linux/man-pages/man7/pthreads.7.html)
- [The Little Book of Semaphores — Allen B. Downey](https://greenteapress.com/wp/semaphores/)
- [Synchronization Problems — University of California, Berkeley](https://people.eecs.berkeley.edu/~kubitron/courses/cs162-F05/hand-outs/synch-problems.html)
- [Documentação do Valgrind](https://valgrind.org/docs/manual/manual.html)
- [Documentação do GCC](https://gcc.gnu.org/onlinedocs/)

## Contexto acadêmico

**Disciplina:** Sistemas Operacionais  
**Instituição:** Instituto Federal do Norte de Minas Gerais (IFNMG)  
**Ano:** 2026  
**Trabalho:** Controle de Movimentação de Robôs em Hospital

Este repositório acompanha o desenvolvimento de uma atividade acadêmica voltada ao aprendizado de programação concorrente, gerenciamento de threads e sincronização de recursos compartilhados em Sistemas Operacionais.
