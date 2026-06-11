# Sistema de Manutenção de Contas

Este é o código da atividade sobre arquivos binários em C. Eu criei um sistema simples de gerenciamento de contas de clientes.

## Como funciona

O programa salva tudo em um arquivo chamado `contas.dat`. Se o arquivo ainda não existir, o sistema cria ele na hora com 100 posições vazias. Isso foi feito para podermos usar o `fseek()` e cadastrar o cliente direto na posição que o usuário escolher no menu, igual pedia o exercício.

### Opções do Menu:
- **Opção 1:** Você digita a posição que quer salvar e o programa usa `fseek()` e `fwrite()` para escrever o registro no lugar certo do arquivo.
- **Opção 2 e 3:** O programa lê o arquivo com `fread()` e procura o número da conta. Na hora de atualizar o saldo, uso o `fseek()` para voltar um pouco e escrever por cima usando o `fwrite()`.
- **Opção 4:** Para encerrar a conta, eu gravo um cliente "vazio" com o número da conta igual a 0 em cima do cliente que estava lá.
- **Opção 5:** Lista todo mundo do arquivo que tem a conta diferente de 0.
- **Opção 6:** Chama a função `rewind()` para voltar a leitura pro começo do arquivo e repete a listagem.
- **Opção 7:** Fecha o arquivo e encerra a execução do programa.

Tudo foi testado e os registros de tamanho fixo estão gravando normalmente!