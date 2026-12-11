/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Welcome.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davmendo <davmendo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 09:27:36 by davmendo          #+#    #+#             */
/*   Updated: 2026/12/11 10:56:11 by davmendo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WELCOME_HPP
#define WELCOME_HPP

class Client;

/*
welcome (issue #14, RFC 2812 5.1)

o registro tem tres pecas: PASS com a senha certa, NICK e USER. cada um dos
tres comandos guarda a sua no Client e chama tryWelcome(). a chamada que
encontra as tres presentes, seja qual for a ordem em que chegaram, marca o
cliente como registrado e envia 001, 002, 003 e 004, nessa ordem.

nao faz nada se falta alguma peca ou se o cliente ja esta registrado: por
isso o welcome sai uma unica vez por cliente.
*/
void	tryWelcome(Client &client);

#endif
