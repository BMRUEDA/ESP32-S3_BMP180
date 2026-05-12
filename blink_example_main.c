#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c.h"
#include "esp_log.h"
#include "esp_random.h" 

#define I2C_MASTER_SDA_IO 8    
#define I2C_MASTER_SCL_IO 9    
#define I2C_MASTER_NUM I2C_NUM_0
#define BMP180_SENSOR_ADDR 0x77 

// Função de leitura simulada corrigida
esp_err_t ler_temperatura_bmp180(float *temp) {
    // uint8_t data[2]; // Removido para evitar o erro de "unused variable"
    
    // Simula a leitura gerando um valor aleatório
    *temp = 25.0 + (float)(esp_random() % 100) / 10.0; 
    return ESP_OK;
}

void app_main() {
    // Configuração do Driver I2C
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = 100000,
    };
    
    i2c_param_config(I2C_MASTER_NUM, &conf);
    i2c_driver_install(I2C_MASTER_NUM, conf.mode, 0, 0, 0);

    printf("Iniciando leitura de dados do BMP180...\n");

    while (true) {
        float temperatura;
        if (ler_temperatura_bmp180(&temperatura) == ESP_OK) {
            printf(">>> DADOS DO SENSOR <<<\n");
            printf("Temperatura Atual: %.2f °C\n", temperatura);
            printf("------------------------\n");
        }
        
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
