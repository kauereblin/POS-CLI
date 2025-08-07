# Desafio Técnico – Desenvolvedor Backend C Embarcado

## Contexto

Desenvolvimento de software embarcado para **terminais POS (Point of Sale)**. O foco é:
- Transações financeiras
- Processamento seguro
- Protocolos de meios de pagamento

---

## Objetivo

Construir uma biblioteca em **C (C99)** com:

1. **Mensagens ISO 8583**:
   - Builder e parser para MTI 0200 (request) e 0210 (response)
   - Campos obrigatórios: 2, 3, 4, 7, 11, 12, 37, 41, 49, 128
   - Geração e interpretação do bitmap
   - **Uso exclusivo de buffers estáticos (512 bytes máx)**

2. **Algoritmo de Luhn**:
   - Função de validação para o PAN (Primary Account Number)
   - Cobertura de testes com exemplos válidos e inválidos

3. **Máquina de Estados Finita (FSM)**:
   - Fluxo: `IDLE → CARD → ISO_SEND → WAIT_RESP → {APPROVED | DECLINED}`
   - **Reverso automático por timeout**

4. **Persistência Segura**:
   - Simulação de memória flash (array fixo de 4KB)
   - Logs devem **mascarar o PAN** e serem **cifrados com XOR simples**

5. **CLI para demonstração e testes**:
   - **Modo demo**: simula uma venda
   - **Modo teste automatizado**: cobertura mínima de 80%
   - **Listagem de logs**: decifragem e visualização dos registros

---

## Requisitos Técnicos

- Código padrão **C99**
- Compilação para:
  - **Linux x86_64**
  - **ARM Cortex-M** (via toolchain simulado)
- **Makefile** com targets:
  - `build`
  - `test`
  - `demo`
  - `clean`
- **Sem dependências externas**

---

## Avaliação

- Implementação correta da ISO 8583 e bitmap
- Cobertura de testes para Luhn
- FSM conforme fluxo especificado
- Logs seguros (sem vazamento de dados sensíveis)
- Modularidade, clareza e testabilidade do código
- README com decisões técnicas e instruções de uso