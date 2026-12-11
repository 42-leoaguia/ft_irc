/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   User.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davmendo <davmendo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:21:36 by davmendo          #+#    #+#             */
/*   Updated: 2026/12/11 10:55:53 by davmendo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef USER_HPP
#define USER_HPP

#include "Command.hpp"

/*
USER <username> <modo> <nao usado> <realname> (issue #13, RFC 2812 3.1.3)

terceiro passo do registro, por exemplo "USER alice 0 * :Alice Silva".
so o primeiro e o quarto parametros sao guardados: o username entra no
prefixo ":nick!user@host" e o realname e o nome por extenso.

	aceito                    -> nenhuma resposta
	menos de 4 parametros     -> 461 ERR_NEEDMOREPARAMS
	registro ja terminado     -> 462 ERR_ALREADYREGISTRED
*/
class User : public Command
{
public:
	User();
	virtual ~User();

	virtual void	execute(Server &server,
						Client &client,
						const std::vector<std::string> &params);
};

#endif
