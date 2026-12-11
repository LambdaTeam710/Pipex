#include "pipex.h"

int	main(int	argc, char	**argv, char	**envp)
{
	int	status;
	t_pipex data;

	if (argc != 5)
	{
		ft_putendl_fd("Usage: ./pipex file1 cmd1 cmd2 file2\n", STDERR_FILENO);
		return (FAILURE);
	}

	data.infile = argv[1];
	data.cmd1 = argv[2];
	data.cmd2 = argv[3];
	data.outfile = argv[4];
	data.fd_in = -1;
	data.fd_out = -1;
	data.cmd1_args = NULL;
	data.cmd2_args = NULL;
	data.envp = NULL;
	data.cmd1_path = NULL;
	data.cmd2_path = NULL;
	if (cmd_parsing(&data) == FAILURE)
		return (FAILURE);
	data.envp = envp;
	data.cmd1_path = path_resolv(data.cmd1_args[0], data.envp);
	if (!data.cmd1_path)
	{
		ft_putstr_fd("Pipex : ", STDERR_FILENO);
		ft_putstr_fd(data.cmd1, STDERR_FILENO);
		ft_putendl_fd(" : Command 1 Not Found!", STDERR_FILENO);
		array_free(data.cmd1_args);
		array_free(data.cmd2_args);
		return (127);
	}
	data.cmd2_path = path_resolv(data.cmd2_args[0], data.envp);
	if (!data.cmd2_path)
	{
		ft_putstr_fd("Pipex : ", STDERR_FILENO);
		ft_putstr_fd(data.cmd2, STDERR_FILENO);
		ft_putendl_fd(" : Command 2 Not Found!", STDERR_FILENO);
		free(data.cmd1_path);
		array_free(data.cmd1_args);
		array_free(data.cmd2_args);
		return (127);
	}
	status = run_pipex(&data);
	free(data.cmd1_path);
	free(data.cmd2_path);
	array_free(data.cmd1_args);
	array_free(data.cmd2_args);
	return (status);
}
