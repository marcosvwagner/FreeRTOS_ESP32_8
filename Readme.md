# Experimento 8b: Comunicação entre Tarefas com Fila (Queue) e core diferentes

Crie um programa que crie:  
> a) Uma tarefa produtora, rodando no Core 0, que gera valores numéricos crescentes e os envia para uma fila;

```
  xTaskCreatePinnedToCore
  (
    TarefaProdutora,   /* Tarefa ou Função  */
    "TarefaProdutora",       /* Nome da Tarefa ou Função  */
    10000,            /* Tamanho da Pilha  */
    NULL,             /* Parâmetro de Entrada  */
    1,                /* Prioridade da Tarefa  */
    NULL,              /* Identificador da Tarefa  */
    1
  );  


  void TarefaProdutora( void * parameter )
{ 
  Serial.print("Rodando no Core: ");
  Serial.println(xPortGetCoreID());

  for( int i = 0; i<tamanhodafila; i++ )
  {
    xQueueSendToBack(fila, &i, 100000);
    delay(1000);
  } 
  vTaskDelete( NULL ); 
}

```

> b) Uma tarefa consumidora, rodando no Core 1, que recebe os valores da fila e os imprime na serial.

```
xTaskCreatePinnedToCore
  (
    TarefaConsumidora, /* Tarefa ou Função  */
    "TarefaConsumidora",     /* Nome da Tarefa ou Função  */
    10000,            /* Tamanho da Pilha  */
    NULL,             /* Parâmetro de Entrada  */
    1,                /* Prioridade da Tarefa  */
    NULL,              /* Identificador da Tarefa  */
    0
  );  


void TarefaConsumidora( void * parameter)
{
  int elemento; 
  Serial.print("Rodando no Core: ");
  Serial.println(xPortGetCoreID());
  
  for( int i = 0; i < tamanhodafila; i++ )
  { 
    xQueueReceive(fila, &elemento, portMAX_DELAY);
    Serial.print(elemento);
    Serial.print("|");
    delay(1000);
  }
  vTaskDelete( NULL ); 
}

    ```