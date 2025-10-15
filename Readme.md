# Experiência 8a: Comunicação entre tarefas no ESP32

## 8a2) O que aconteceu?
É criado uma fila, e uma tarefa a preenche com valores incrementados até seu tamanho maximo, por padrão 9. então outra tarafa le e imprime os valores da fila.

## 8a3) Quais são os comandos novos inseridos nesta experiência? Explique o funcionamento de cada um deles.
xQueueCreate = Cria a fila recebendo um valor de tamanho maximo.  
xQueueSendToBack = adiciona um valor no final da fila.  
xQueueReceive = recebe o proximo valor da fila.  