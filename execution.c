#include "pipex.h"

int	run_pipex(t_pipex	*pipex)
{
	int	status1;
	int	status2;
	int	err;

	pipex->fd_in = open(pipex->infile, O_RDONLY);
	if (pipex->fd_in == -1)
	{
		perror("Error fd_in");
		return (FAILURE);
	}
	pipex->fd_out = open(pipex->outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (pipex->fd_out == -1)
	{
		perror("Error fd_out");
		close(pipex->fd_in);
		return (FAILURE);
	}
	if (pipe(pipex->pipefd) == -1)
	{
		close(pipex->fd_in);
		close(pipex->fd_out);
		perror("Error Creating Pipe");	
		return (FAILURE);
	}
	pipex->pid1 = fork();
	if (pipex->pid1 == -1)
	{
		close(pipex->pipefd[0]);
		close(pipex->pipefd[1]);
		close(pipex->fd_in);
		close(pipex->fd_out);
		perror("Error Creating Child Process 1");
		return (FAILURE);
	}
	if (pipex->pid1 == 0)
	{
		close(pipex->fd_out);
		close(pipex->pipefd[0]);
		if (dup2(pipex->fd_in, STDIN_FILENO) == -1)
			exit(FAILURE);
		if (dup2(pipex->pipefd[1], STDOUT_FILENO) == -1)
			exit(FAILURE);
		close(pipex->fd_in);
		close(pipex->pipefd[1]);
		execve(pipex->cmd1_path, pipex->cmd1_args, pipex->envp);
		err = errno;
		perror("Error Executing command 1");
		if (err == ENOENT)
			exit(127);
		if (err == EACCES || err == EISDIR)
			exit(126);
		exit(FAILURE);
	}

	pipex->pid2 = fork();
	if (pipex->pid2 == -1)
	{
		waitpid(pipex->pid1, NULL, 0);
		close(pipex->pipefd[0]);
		close(pipex->pipefd[1]);
		close(pipex->fd_in);
		close(pipex->fd_out);
		perror("Error Creating Child Process 2");
		return (FAILURE);
	}
	if (pipex->pid2 == 0)
	{
		close(pipex->fd_in);
		close(pipex->pipefd[1]);
		if (dup2(pipex->fd_out, STDOUT_FILENO) == -1)
			exit(FAILURE);
		if (dup2(pipex->pipefd[0], STDIN_FILENO) == -1)
			exit(FAILURE);
		close(pipex->fd_out);
		close(pipex->pipefd[0]);
		execve(pipex->cmd2_path, pipex->cmd2_args, pipex->envp);
		err = errno;
		perror("Error Executing Command 2");
		if (err == ENOENT)
			exit(127);
		if (err == EACCES || err == EISDIR)
			exit(126);
		exit(FAILURE);
	}

	else
	{
		close(pipex->pipefd[0]);
		close(pipex->pipefd[1]);
		close(pipex->fd_in);
		close(pipex->fd_out);
		if (waitpid(pipex->pid1, &status1, 0) < 0)
		{
			waitpid(pipex->pid2, &status2, 0);
			return (FAILURE);
		}
		if (waitpid(pipex->pid2, &status2, 0) < 0)
			return (FAILURE);
		if (WIFEXITED(status2))
			return (WEXITSTATUS(status2));
		if (WIFSIGNALED(status2))
			return (128 + WTERMSIG(status2));
		else
			return (FAILURE);
			
	}
}
