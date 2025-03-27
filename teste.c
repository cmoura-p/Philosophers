#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define NUM_CHILDREN 3 // Número de processos filhos

int main() {
    int pipefd[2]; // Um único pipe compartilhado
    pid_t pid;
    char buffer[100];

    // Criar o pipe
    if (pipe(pipefd) == -1) {
        perror("Erro ao criar pipe");
        exit(1);
    }

    // Criar múltiplos processos filhos
    for (int i = 0; i < NUM_CHILDREN; i++) {
        pid = fork();

        if (pid < 0) {
            perror("Erro ao criar processo filho");
            exit(1);
        }

        if (pid == 0) {
            // Código do processo filho

            close(pipefd[0]); // Fecha a leitura (só vai escrever)

            // Criando mensagem única para cada filho
            char mensagem[50];
            sprintf(mensagem, "Filho %d enviando mensagem!", i + 1);

            write(pipefd[1], mensagem, strlen(mensagem) + 1);

            close(pipefd[1]); // Fecha a escrita após enviar
            exit(0); // Termina o processo filho
        }
    }

    // Código do processo pai
    close(pipefd[1]); // Fecha a escrita (só vai ler)

    // O pai lê as mensagens dos filhos
    printf("Pai aguardando mensagens...\n");
    for (int i = 0; i < NUM_CHILDREN; i++) {
        read(pipefd[0], buffer, sizeof(buffer));
        printf("Pai recebeu: %s\n", buffer);
    }

    close(pipefd[0]); // Fecha leitura após terminar

    // Espera todos os filhos terminarem
    for (int i = 0; i < NUM_CHILDREN; i++) {
        wait(NULL);
    }

    return 0;
}
