/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   forkx2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 16:37:22 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/03/27 19:11:06 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <pthread.h>

int	main(int argc, char **argv)
{
	int	fd[2];
	//	fd[0] read
	//	fd[1] write
	pid_t	pid;
	int x;
	char *frase[3];

	if (pipe(fd) == -1)
	{
		printf("Deu ruim no PIPE\n");
		return (1);
	}
	x = 0;
	while (x < 3)
	{
		pid = fork();		// criando um novo processo (+ 1 filho na primeira / +2 filhos na segunda)
		if (pid == -1)
		{
			printf("Erro nos FORK\n");
			return (2);
		}
		if (pid == 0)		// processo do filho mais velho (1962)
		{
			close(fd[0]);
			write(fd[1], &frase[x], sizeof(frase[x]));
			close(fd[1]);
		}
		x++;
	}

	printf("Pai esperando mensagens....\n");
	while (wait(NULL) != -1 || errno != ECHILD)
	{
		char *fraserr;
		close(fd[1]);
		read(fd[0], &fraserr, sizeof(fraserr));
		close(fd[0]);
		printf("%s\n", fraserr);
	}
	return (0);
}





