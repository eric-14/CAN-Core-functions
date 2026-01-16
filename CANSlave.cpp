/**
 * @param 
 *        DeviceID - identifiers for the device 
 */
#define NUM_OF_CAN_DEVICES =  8; 


/**
 * For example Pressure will have device ID 2 and 3 
 * Thus there will be a CAN Message for device 2 and 3 
 * 
 */
typedef struct  CANMessage {
    uint8_t deviceID; 
    uint8_t messages[8]; 
} CANMessage; 

typedef struct CANDevice
{   
    // Slave nodes device IDs in master 
    const static uint8_t num_current_DeviceIDs = 2;
    uint8_t current_deviceID[num_current_DeviceIDs]; 

    //master storage location for all data points 
    const static uint8_t num_Slaves = 7; 
    uint8_t slaveIDs[num_Slaves]; //respective Slave Node IDs
    CANMessage SlaveMessages[num_Slaves]; 
  
    uint8_t health = 0; 
    TickType_t last_heatbeat = 0;
    //Transmit data params 
    uint32_t timer_pulse = 1000; 
    unsigned long lastSend = 0;
    // where are you sending data 

    //length of data 
    const static uint8_t data_length = 16; 
    uint8_t transmit_dataBuffer[data_length]; 

}CANDevice;

typedef struct CANTrackerByMaster{
    CANDevice devices[8]; 
}CANTrackerByMaster; 


/**
 * Master Node function to receive all data from slave nodes
 * The function receives CAN messages from slaves 
 * and appends that information to the CANDevice location. 
 * 
 * Todo: 
 *      Read CAN Messages from storage location and them to Queues 
 *      Add Notification to the system to notify you need to update data queues 
 * Appends the 
 * 
 */
/**
 * Slave nodes Trasmitting data to master 
 * Define the CAN device object and you are set to start transmitting data; 
 * 
 * Add Slave IDS
 * Transmit data 
 */
void CANBusTransmit(CANDevice *device)
{
      
  if (millis() - device->lastSend > device->timer_pulse) {  // Send every second
    device->lastSend = millis();
    
  
    for(int m =0; m < device->num_current_DeviceIDs ; m++ )
    {
        // Request data from slave
        memset(&txFrame, 0, sizeof(txFrame));
        txFrame.identifier = device->current_deviceID[m];  // Send to slave
        txFrame.extd = 0;
        txFrame.data_length_code = device->data_length > 8 ? 8 : device->data_length;
        for(int i = 0; i < 8; i ++)
        {
            txFrame.data[i] = device->transmit_dataBuffer[m * 8 + i];  
        }
      
        // Command: send data
        
        if (ESP32Can.writeFrame(txFrame)) {
          Serial.println("Sent data request to slave");
        }
        xTaskDelay(pdTICKS_TO_MS(200)); 
        device->last_heatbeat = xTaskGetTickCount();
    }
  
  }
  xTaskDelay(pdTICKS_TO_MS(1000));
}