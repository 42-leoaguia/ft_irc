/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: liafonse <liafonse@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 19:23:40 by davmendo          #+#    #+#             */
/*   Updated: 2026/10/13 18:10:13 by liafonse         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_IRC_CLIENT_HPP
#define FT_IRC_CLIENT_HPP

#include <cstddef>	// size_t
#include <string>	// std::string

/*
o server cria um client em acceptClient() para cada conexao aceita e o apaga
em disconnect(). 

o client só guarda dados: quem chama recv(), send() e close() é sempre o Server
o que ele guarda hoje:
- o fd e o IP da conexão;
- o buffer de entrada (_in), onde os bytes esperam até formar uma linha;
- o registro (issues #11 a #14): se o PASS veio com a senha certa, o nickname
  do NICK, o username e o realname do USER, e se o welcome ja foi enviado.
*/
class Client
{
public:
	// RFC 2812: uma mensagem IRC tem no máximo 512 bytes, contando o "\r\n".
	// entao o texto de uma linha, sem o "\r\n", tem no maximo
	// MAX_LINE - 2 = 510 bytes
	static const size_t	MAX_LINE = 512;

	// fd: socket devolvido por accept(). host: IP do cliente em texto
	Client(int fd, const std::string &host);
	// nao fecha o _fd: o socket é do server, que o fecha em disconnect()
	~Client();

	// getters
	int					getFd() const;
	const std::string	&getHost() const;
	const std::string	&getNickname() const;   // usado pelo Channel
	const std::string	&getUsername() const;   // usado pelo Channel

	// quem valida o nick (caracteres, tamanho, se ja tem dono) e o comando
	// NICK (issue #12): aqui so se guarda
	void				setNickname(const std::string &nickname);

	// o comando USER (issue #13) preenche os dois de uma vez. o realname e
	// o texto livre do fim do USER, por exemplo "Alice Silva"
	const std::string	&getRealname() const;
	void				setUser(const std::string &username,
							const std::string &realname);

	// ":nick!user@host" (contrato 4.4 do RULES.md): o prefixo das mensagens
	// deste cliente que o servidor repassa aos outros
	std::string			prefix() const;

	// false ate o registro terminar (welcome, issue #14). antes disso o
	// dispatch so aceita PASS, NICK, USER, QUIT e PING: o resto recebe 451
	bool				isRegistered() const;
	// so o welcome (issue #14) chama isto, e uma unica vez por cliente
	void				setRegistered();

	// true depois de um PASS com a senha certa (issue #11). enquanto for
	// false, NICK e USER nao completam o registro
	bool				isPassOk() const;
	void				setPassOk(bool ok);

	// envia uma resposta numerica do servidor a este cliente:
	//   ":ircserv <code> <nick> <params>"
	// o <nick> e "*" enquanto o cliente nao tem um (RFC 2812). exemplo:
	//   reply(ERR_NICKNAMEINUSE, "david :Nickname is already in use")
	//   -> ":ircserv 433 * david :Nickname is already in use"
	void				reply(const std::string &code, const std::string &params);

	// TODO issue #6: vira queue(). por enquanto não envia nada
	void	sendMessage(const std::string &msg);

	// guarda os len bytes que o recv() devolveu, mesmo que sejam meio comando
	void	appendToInBuffer(const char *data, size_t len);
	// tira do buffer a próxima linha completa, já sem o "\r\n". devolve false,
	// sem mexer em out, quando ainda não há linha completa.
	// linhas com mais de 510 bytes são descartadas
	bool	extractLine(std::string &out);
	// true quando o pedaço sem "\n" já passou de 510 bytes: ele nunca vai virar
	// uma linha válida, então o Server derruba o cliente
	bool	inputOverflow() const;

private:

	Client(const Client &);
	Client &operator=(const Client &);

	int			_fd;		// socket desta conexão
	std::string	_host;		// IP do cliente, ex.: "127.0.0.1"
	std::string	_nickname;	// preenchido pelo NICK (issue #12)
	std::string	_in;		// bytes que ainda não formaram uma linha completa
	//issue #18 - added username field and empty getter function needed for the issue 18 tests.
	std::string _username;
	std::string	_realname;	// preenchido pelo USER (issue #13)
	bool		_registered;	// vira true no welcome (issue #14)
	bool		_passOk;		// vira true no PASS com a senha certa (issue #11)
};

#endif
