/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putuns_base_fd.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/03 12:19:48 by abonnet           #+#    #+#             */
/*   Updated: 2025/02/06 10:07:58 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putuns_base_fd(unsigned int n, char *base, int fd)
{
	int				count;
	unsigned int	b;

	b = ft_strlen(base);
	count = 0;
	if (n < b)
	{
		count += ft_putchar_fd(base[n], fd);
	}
	else
	{
		count += ft_putuns_base_fd(n / b, base, fd);
		count += ft_putuns_base_fd(n % b, base, fd);
	}
	return (count);
}
