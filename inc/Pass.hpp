/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Pass.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davmendo <davmendo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:12:33 by davmendo          #+#    #+#             */
/*   Updated: 2026/12/11 10:55:48 by davmendo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PASS_HPP
#define PASS_HPP

#include "Command.hpp"

/*
PASS <senha> (issue #11, RFC 2812 3.1.1)

primeiro passo do registro: o cliente prova que sabe a senha do servidor.
so marca o cliente (Client::setPassOk): quem termina o registro e o welcome
(issue #14), quando PASS, NICK e USER ja chegaram.

	senha certa               -> nenhuma resposta
	senha errada              -> 464 ERR_PASSWDMISMATCH
	sem parametro             -> 461 ERR_NEEDMOREPARAMS
	registro ja terminado     -> 462 ERR_ALREADYREGISTRED
*/
class Pass : public Command
{
public:
	Pass();
	virtual ~Pass();

	virtual void	execute(Server &server,
						Client &client,
						const std::vector<std::string> &params);
};

#endif
