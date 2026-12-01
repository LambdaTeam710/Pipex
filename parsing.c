#include "pipex.h"

int	cmd_parsing(t_pipex	*pipex)
{
	pipex->cmd1_args = NULL;
	pipex->cmd2_args = NULL;

	pipex->cmd1_args = ft_split(pipex->cmd1, ' ');
	if (!pipex->cmd1_args)
		return (FAILURE);
	pipex->cmd2_args = ft_split(pipex->cmd2, ' ');
	if (!pipex->cmd2_args)
	{
		array_free(pipex->cmd1_args);
		pipex->cmd1_args = NULL;
		return (FAILURE);
	}
	return (SUCCESS);
}
