/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fork.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 15:18:09 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/03/27 16:29:34 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// gcc -c -pthread main.c -o main

// CodeVault		- videos 1 a 5
// sobre fork
// creating process (child)
// waiting for a process to end (parent)
// multiple forks


// CodeVault	- ver videos de forks and pipes(6, 7 e 8)
//				- principalmente o video 8, sobre FIFOs
// Communicating between process without "copying the memory over"
// ou seja, tenho uma memoria alocada dinamicamente
//			faco um fork e sobrescrevo a memoria
//			NAO eh isso que queremos
// o que seria se tivesse alguma informacao que queremos enviar do
// processo pai para o processo filho? Depois que tenha sio feito o fork
// SOLUCAO para isso: PIPE


// while (wait(NULL) != -1 || errno != ECHILD) {forma de esperar para todos
//												os processos que precisam terminar}
// #include <errno.h>

//				- ver videos de threads


#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <pthread.h>

int	main(int argc, char **argv)
{
	int	id;

	id = fork();		// criando um novo processo
	if (id == -1)
	{
		printf("Erro no FORK");
		return (2);
	}
	if (id == 0)		// processo filho
		printf("Aqui eh o processo filho %d\n", getpid());
	else				// processo pai
	{
		wait(NULL);
		printf("Aqui eh o processo pai %d\n", getppid());
	}
	return (0);
}
