/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putptr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/03 12:19:48 by abonnet           #+#    #+#             */
/*   Updated: 2025/02/06 09:55:45 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	putptr(unsigned long long p, int fd)
{
	int	count;

	count = 0;
	if (p < 16)
	{
		if (p < 10)
			count += ft_putchar_fd('0' + p, fd);
		else
			count += ft_putchar_fd('a' + p - 10, fd);
	}
	else
	{
		count += ft_putptr_fd(p / 16, fd);
		count += ft_putptr_fd(p % 16, fd);
	}
	return (count);
}

int	ft_putptr_fd(unsigned long long p, int fd)
{
	int	count;

	count = ft_putstr_fd("0x", fd);
	count += putptr(p, fd);
	return (count);
}
