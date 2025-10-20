#include <Arduino.h>


/*Inicia a fila*/
QueueHandle_t fila;
int tamanhodafila = 20;
 
void setup() 
{ 
  Serial.begin(115200); 
  /* Cria uma fila de até 50 elementos com tamanho int  */
  fila = xQueueCreate( tamanhodafila, sizeof( int ) ); 
  /* Se a fila estiver vazia retorna mensagem de erro */
  if(fila == NULL)
  {
    Serial.println("Erro ao criar a fila");
  } 
  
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
 
}
 
void loop() 
{
  delay(5000);
}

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