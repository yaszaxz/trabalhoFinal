# Trabalho Final - Inventário de RPG

Este programa foi desenvolvido em **linguagem C** e explora os seguintes conceitos fundamentais de programação:

* Matrizes;
* Relação entre matrizes;
* Funções;
* Um sistema CRUD simplificado.

---

## ⚙️ Como Funciona

O sistema opera com base em **3 matrizes principais** interligadas:

1. **Matriz de Cadastro de Itens:** Determina quais itens existem dentro do programa.
2. **Matriz de Capacidade:** Define o limite máximo que cada item pode ocupar no inventário.
3. **Matriz de *Drops*:** Registra em qual jogada uma quantidade $x$ de um item $y$ foi obtida.

> **Lógica de Relacionamento:** A conexão entre as matrizes depende diretamente do índice da matriz de itens. Por exemplo, o **índice 0** da matriz de capacidade corresponde exatamente ao limite do item localizado no **índice 0** da matriz de itens. Essa mesma lógica de indexação aplica-se à matriz de *drops*.

---

## 💻 Comandos do Programa

Cada funcionalidade do sistema é modularizada e executada por uma função específica. Os seguintes comandos estão implementados:

* **Menu:** Exibido inicialmente e após cada ação do usuário, apresentando a lista de comandos disponíveis para escolha.
* **Inserir item:** Cria um novo item e o adiciona na matriz de cadastro de itens.
* **Listar todos os itens:** Exibe todos os itens cadastrados juntamente com seus respectivos limites de capacidade.
* **Consultar um item:** Permite que o usuário informe o nome/código de um item específico para visualizar todas as suas informações detalhadas.
* **Remover um item:** Solicita ao usuário qual item ele deseja remover do inventário.
* **Listagem completa:** Exibe o estado atual e completo do inventário do jogador.