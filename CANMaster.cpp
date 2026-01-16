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


void CANBusReceive(CANDevice *device)
{
    if (ESP32Can.readFrame(rxFrame, 100)) {
        // Frame has been received 
        uint8_t k = 0;

        for(int i = 0; i < device->num_Slaves; i++)
        {
            if(rxFrame.identifier == device->slaveIDs[i])
            {
                //received a frame belonging to the device 
                CANMessage message; 
                message.deviceID = rxFrame.identifier; 
                for(int p = 0; p < 8; p++)
                {
                  message.messages[i] = rxFrame.data[p]; 
                }              
                device->SlaveMessages[rxFrame.identifier] = message; 
              }
                device->last_heatbeat = xTaskGetTickCount();
            }
        }       
}


