✈️ Sistema de Gerenciamento de Voos

Este projeto é um sistema em linguagem C que simula o gerenciamento de voos em uma companhia aérea fictícia chamada "Voe Sempre, Voe Feliz".
O sistema roda em console interativo, permitindo a inclusão, alteração, exclusão e pesquisa de voos, com interface de menus estilizados em cores ANSI.

🚀 Funcionalidades

Incluir voo → Cadastro de um novo voo (código, origem, destino e até 5 escalas).

Alterar voo → Permite modificar os dados de um voo existente.

Apagar voo → Remove um voo do sistema.

Pesquisar voos por cidade de origem → Mostra todos os voos que partem de uma determinada cidade.

Pesquisar menor voo entre cidades → Exibe o voo entre duas cidades com o menor número de escalas.

Pesquisar todos os voos entre cidades → Lista todos os voos disponíveis entre origem e destino escolhidos.

Mostrar todos os voos cadastrados → Lista detalhada de todos os voos armazenados.

Sair do sistema → Finaliza a execução do programa.

🛠️ Tecnologias utilizadas

Linguagem C

Biblioteca padrão stdio.h, string.h, ctype.h, locale.h

Uso de ANSI Escape Codes para cores e estilos

Estruturas de dados (struct) para manipulação dos voos

Funções e modularização para organização do código

📂 Estrutura de Dados

Cada voo é armazenado em uma estrutura struct Voo, contendo:

Código do voo

Cidade de origem

Cidade de destino

Número de escalas (máx. 5)

Lista de cidades de escala

🎮 Interface

O sistema conta com um menu interativo no terminal, exibindo opções numeradas e coloridas:

+------------------------------------------------------------------+
|               bem vindo ao VOE SEMPRE, VOE FELIZ                 |
+------------------------------------------------------------------+
| (1) -> Incluir voo                                               |
| (2) -> Alterar voo                                               |
| (3) -> Apagar voo                                                |
| (4) -> Pesquisar voos por cidade de origem                       |
| (5) -> Pesquisar menor voo entre cidades                         |
| (6) -> Pesquisar todos os voos entre cidades                     |
| (7) -> Mostrar todos os voos                                     |
+------------------------------------------------------------------+
| (8) -> Sair do sistema                                           |
+------------------------------------------------------------------+

🎯 Objetivo

Este projeto foi desenvolvido com foco em:

Praticar estruturas em C (struct)

Exercitar manipulação de strings e funções auxiliares

Implementar menus interativos no terminal

Criar um sistema que simula, de forma simplificada, a gestão de voos em uma companhia aérea
