/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Nick.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davmendo <davmendo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 13:16:14 by davmendo          #+#    #+#             */
/*   Updated: 2026/12/11 10:55:41 by davmendo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef NICK_HPP
#define NICK_HPP

#include "Command.hpp"

/*
NICK <nickname> (issue #12, RFC 2812 3.1.2)

escolhe o nick durante o registro, ou troca-o depois.

	sem parametro                       -> 431 ERR_NONICKNAMEGIVEN
	caractere invalido, comeca com
	digito ou passa de 30 caracteres    -> 432 ERR_ERRONEUSNICKNAME
	nick ja e de outro cliente          -> 433 ERR_NICKNAMEINUSE
	aceito, antes do welcome            -> nenhuma resposta
	aceito, ja registrado               -> ":antigo!user@host NICK :novo" para
	                                       o cliente e para quem divide canal
	                                       com ele

a comparacao entre nicks nao diferencia maiusculas de minusculas.
*/
class Nick : public Command
{
public:
	Nick();
	virtual ~Nick();

	virtual void	execute(Server &server,
						Client &client,
						const std::vector<std::string> &params);
};

#endif
