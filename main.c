#include "pipex.h"

int	main(int	argc, char	**argv, char	**envp)
{
	int	status;
	int	i;
	t_pipex data;

	(void)envp;

	if (argc != 5)
	{
		write(STDERR_FILENO, "Usage: ./pipex file1 cmd1 cmd2 file2\n", 37);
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
	if (cmd_parsing(&data) == FAILURE)
		return (FAILURE);
	i = 0;
	while (data.cmd1_args && data.cmd1_args[i])
	{
		ft_putendl_fd(data.cmd1_args[i], 2);
		i++;
	}
	i = 0;
	while (data.cmd2_args && data.cmd2_args[i])
	{
		ft_putendl_fd(data.cmd2_args[i], 2);
		i++;
	}
	status = run_pipex(&data);
	array_free(data.cmd1_args);
	array_free(data.cmd2_args);
	return (status);
}
