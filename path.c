#include "pipex.h"

static char	*build_path(char	*dir, char	*cmd)
{
	char	*with_slash;
	char	*full_path;

	if (!dir || !cmd)
		return (NULL);
	with_slash = ft_strjoin(dir, "/");
	if (!with_slash)
		return (NULL);
	full_path = ft_strjoin(with_slash, cmd);
	free(with_slash);
	return (full_path);
}

char	*path_resolv(char	*cmd, char	**envp)
{
	int	i;
	int	j;
	char	*temp_path;
	char	**temp_envp;

	if (!cmd || cmd[0] == '\0')
		return (NULL);
	i = 0;
	while (cmd[i] != '\0')
	{
		if (cmd[i] == '/')
		{
			if (access(cmd, F_OK | X_OK) == 0)
			{
				temp_path = ft_strdup(cmd);
				return (temp_path);
			}
			else
				return (NULL);
		}
		i++;
	}
	if (!envp)
		return (NULL);
	temp_envp = NULL;
	i = 0;
	while (envp[i])
	{
			if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			{
				temp_envp = ft_split(envp[i] + 5, ':');
				if (!temp_envp)
					return (NULL);
				j = 0;
				while (temp_envp[j])
				{
					temp_path = build_path(temp_envp[j], cmd);
					if (temp_path && access(temp_path, F_OK | X_OK) == 0)
					{
						array_free(temp_envp);
						return (temp_path);
					}
					free(temp_path);
					j++;
				}
				array_free(temp_envp);
				return (NULL);
			}
			i++;
	}
	return (NULL);
}

