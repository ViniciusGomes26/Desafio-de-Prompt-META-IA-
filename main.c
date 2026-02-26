#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h" // driver de pinos

/* OBJETIVO: Baseado no desafio proposto pelo GERMINI(IA) era preciso codificar um sensor que reage se a temperatura aumentar, seguindo 4 diferentes parametros, aquecendo, em operação, resfriamento, erro critico, de tal maneira que possa monitorar maquinas e previnir prejuízos */
void app_main() {
 
  gpio_set_direction(5,GPIO_MODE_OUTPUT); 
  gpio_set_direction(2,GPIO_MODE_OUTPUT);

  //Definiçao de variaveis:
    float temp_atual=90.0;            // temperatura atuante
    bool sistema_travado=false;       // definição para a maquina reiniciar: variável tipo Booleana de True or False
    int aquecendo= 100.0;             // variável para estabelecer um parametro de limite entre os ifs
    int operacao_normal= 180.0;       // parametro limite
    int resfriando= 230.0;            // parametro limite
    int erro_critico= 260.0;          // parametro limite

      while(1) {        // loop para aumento da temperatura 
        temp_atual++;   // a cada loop haverá o aumento no valor da variável 

        if (!sistema_travado){                        
          printf("Temp: %f ! \n", temp_atual);      // Retorno de controle da temperatura

            if ( temp_atual>= aquecendo && temp_atual< operacao_normal){    // estagio inicial de monitoramento, com dois pârametros, para não executar mais de um if ao mesmo tempo
              printf("Aquecendo! \n");
            }

            if( temp_atual>= operacao_normal && temp_atual> aquecendo){    // estagio secundário de monitoramento, com dois pârametros, para não executar mais de um if ao mesmo tempo
              printf("Operação Normal! \n");
            }

            if ( temp_atual>=resfriando && temp_atual> operacao_normal){    // estagio terciário de monitoramento, com dois pârametros, para não executar mais de um if ao mesmo tempo
              printf("Resfriando! \n");
              gpio_set_level(5,1); // cooler
            }

            if ( temp_atual>=erro_critico && temp_atual> resfriando){    // estagio final de monitoramento, com dois pârametros, para não executar mais de um if ao mesmo tempo

              printf ("ERRO CRITICO! \n");
              gpio_set_level(5,1);    // cooler e led de emergência 
              gpio_set_level(2,1);
                  
                } 
              }
            else {      // caso não execute nenhuma das ações acima o sistema será travado e reiniciado
              printf("Sistema Travado!");
            }
         vTaskDelay(900 / portTICK_PERIOD_MS); // delay para o loop
        }
}

     
    

