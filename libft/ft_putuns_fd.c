/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putuns_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/03 12:13:14 by abonnet           #+#    #+#             */
/*   Updated: 2025/02/03 12:17:14 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putuns_fd(unsigned int u, int fd)
{
	int	count;

	count = 0;
	if (u < 10)
	{
		count += ft_putchar_fd('0' + u, fd);
	}
	else
	{
		count += ft_putuns_fd(u / 10, fd);
		count += ft_putuns_fd(u % 10, fd);
	}
	return (count);
}
