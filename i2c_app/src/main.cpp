#include <iostream>
#include <vector>
#include <iomanip>
extern "C"{
    #include "xgpiops.h"
    #include "xparameters.h"
    #include "xiicps.h"
    #include "sleep.h" // Biblioteka dla funkcji usleep
}

using namespace std;

//========================================
constexpr int pin_in = 10;
constexpr int pin_out = 11;
constexpr int pin_out_emio = 54;
XGpioPs Gpio;

void scan_sr(u32 value, int how_many_tabs);
void scan_isr(u32 value, int how_many_tabs);
void blink();
void init_gpio();

// Funkcja tłumacząca kody błędu na ludzki język
void wyswietlBlad(int status) {
    switch (status) {
        case 0:   std::cout << "SUKCES! Urzadzenie odpowiedzialo."; break;
        case 1:   std::cout << "XST_FAILURE (Ogolny blad - kontroler widzi 0V na linii!)"; break;
        case 273: std::cout << "ARB_LOST (Utrata arbitrazu)"; break;
        case 274: std::cout << "NO_ACK (Brak odpowiedzi - nikt nie slucha)"; break;
        case 275: std::cout << "BUS_BUSY (Magistrala zablokowana)"; break;
        default:  std::cout << "Blad kod: " << std::dec << status; break;
    }
}

void test_i2c(u32 baseAddr)
{

    cout << "------ rozpoczecie testow ----------" << endl;

    cout << "Stowrzenie struktury na i2c" << endl;
    XIicPs i2c_0;

    cout << "Stowrzenie konfiguracji na i2c" << endl;
    XIicPs_Config *Config = XIicPs_LookupConfig(baseAddr);

    if (Config == NULL) {
        std::cout << "Blad: Nie znaleziono konfiguracji I2C!" << std::endl;
        return ;
    }
    else
       cout << "Udalo sie stworzyc konfiguracje i2c" << endl;

    // 2. TWARDY RESET bloku I2C w procesorze
    // Wymuszamy stan spoczynkowy kontrolera przed inicjalizacją
    XIicPs_ResetHw(Config->BaseAddress);
    
    // 3. OPOZNIENIE - 100ms
    // Dajemy czas Pull-upom w FPGA na podciągnięcie linii do 3.3V
    usleep(100000); 

    // 4. Inicjalizacja sterownika
    int Status = XIicPs_CfgInitialize(&i2c_0, Config, Config->BaseAddress);
    if (Status != XST_SUCCESS) {
        std::cout << "Blad inicjalizacji sterownika!" << std::endl;
        return ;
    }
    else 
        cout << "zainicjalizowano sterownik" << endl;

    // 3. Self-test (opcjonalnie, ale warto)
    Status = XIicPs_SelfTest(&i2c_0);
    if (Status != XST_SUCCESS)
        cout << "Self test nie powiodl sie" << endl;
    else
        cout << "Self test udal sie" << endl;
    


    // 5. Ustawienie zegara (100 kHz)
    XIicPs_SetSClk(&i2c_0, 100'000);
    
    //6. sprawdzenie zwartosci rejestrow kontrolnych
    u32 cr_ptr = XIicPs_ReadReg(Config->BaseAddress, XIICPS_CR_OFFSET);
    u32 sr_ptr  = XIicPs_ReadReg(Config->BaseAddress, XIICPS_SR_OFFSET);

    scan_sr(sr_ptr,1);

    u32 mio14_val = Xil_In32(0xF8000738);
    u32 mio15_val = Xil_In32(0xF800073C);
    cout << "wartosc mio14:" << hex << static_cast<int>(mio14_val) << endl;
    cout << "wartosc mio15:" << hex << static_cast<int>(mio15_val) << endl;

    std::cout << "Hardware gotowy. Skanuje adresy..." << std::endl;
    
    u8 TestByte = 0x75;
    std::vector<u32> adresy_do_sprawdzenia = {0x68, 0x69, 0xD0} ; 

    for (auto addr : adresy_do_sprawdzenia) {
        std::cout << "Adres 0x" << std::hex << addr << " -> " << endl;
        auto isr_ptr  = XIicPs_ReadReg(Config->BaseAddress, XIICPS_ISR_OFFSET);

        //PRXED
        cout << "-------- PRZED ---------" << endl;
        isr_ptr  = XIicPs_ReadReg(Config->BaseAddress, XIICPS_ISR_OFFSET);
        sr_ptr  = XIicPs_ReadReg(Config->BaseAddress, XIICPS_SR_OFFSET);
        scan_sr(sr_ptr,1);
        scan_isr(isr_ptr,2);
        //TRANSFER
        // Próba wysłania 1 bajtu
        int SendStatus = XIicPs_MasterSendPolled(&i2c_0, &TestByte, 1, addr);
        //PO
        cout << "-------- PO ---------" << endl;
        isr_ptr  = XIicPs_ReadReg(Config->BaseAddress, XIICPS_ISR_OFFSET);
        sr_ptr  = XIicPs_ReadReg(Config->BaseAddress, XIICPS_SR_OFFSET);        
        scan_sr(sr_ptr,1);
        scan_isr(isr_ptr,2);

        cout << "Status: "<< std::hex << SendStatus << endl;
        wyswietlBlad(SendStatus);
        std::cout << std::endl;

        // Krótkie czyszczenie stanu zajętości szyny
        int timeout = 100000;
        while (XIicPs_BusIsBusy(&i2c_0) && timeout > 0) {
            timeout--;
        }
    }

    std::cout << "--- KONIEC DIAGNOSTYKI ---" << std::endl;
 
    
}
//=======================================================================================================================
int main() {
    test_i2c(XPAR_XIICPS_0_BASEADDR);
    //test_i2c(XPAR_XIICPS_1_BASEADDR);

    init_gpio();

    while(1)
    { 
        blink();
    }
   return 0;
}


void scan_sr(u32 value, int how_many_tabs)
{
    string offset(how_many_tabs, '\t');
    //Bus Active
    if(value & XIICPS_SR_BA_MASK)
        cout << offset << "Bus Active:1 ongoing transfer on the I2C bus" << endl;
    else
        cout << offset << "Bus Active:0 no transfer on the I2C bus" << endl;
    //Receiver Overflow
    if(value & XIICPS_SR_RXOVF_MASK)
        cout << offset << "Receiver Overflow:1 FIFO is full" << endl;
    else
        cout << offset << "Receiver Overflow:0 FIFO is not full" << endl;
    //Transmit Data Valid
    if(value & XIICPS_SR_TXDV_MASK)
        cout << offset << "Transmit Data Valid:1 still a byte of data to be transmitted" << endl;
    else
        cout << offset << "Transmit Data Valid:0 no data to be transmited" << endl;
    //Receiver Data Valid
    if(value & XIICPS_SR_RXDV_MASK)
        cout << offset << "Receiver Data Valid:1 new data to be read from the interface" << endl;
    else
        cout << offset << "Receiver Data Valid:0 NO new data to be read from the interface" << endl;
    //RX read_write
    if(value & XIICPS_SR_RXRW_MASK)
        cout << offset << "RX read_write:1 (Read) ARM is reading data from periph" << endl;
    else
        cout << offset << "RX read_write :0 (Write) ARM is sending data to periph" << endl;


}
void scan_isr(u32 value, int how_many_tabs)
{
    string offset(how_many_tabs, '\t');
    //arbitration lost
    if(value & XIICPS_IXR_ARB_LOST_MASK)
        cout << offset << "arbitration lost:1 master loses bus ownership during a transfer due to ongoing arbitration" << endl;
    else
        cout << offset << "arbitration lost:0 every thing ok" << endl;
    //FIFO receive underflow
    if(value & XIICPS_IXR_RX_UNF_MASK)
        cout << offset << "FIFO receive underflow:1 host attempts to read from the I2C data register more times than the value of the transfer size register plus one" << endl;
    else
        cout << offset << "FIFO receive underflow:0  no underflow" << endl;
    //FIFO transmit overflow
    if(value & XIICPS_IXR_TX_OVR_MASK)
        cout << offset << "FIFO transmit overflow:1 host attempts to write to the I2C data register more times than the FIFO depth" << endl;
    else
        cout << offset << "FIFO transmit overflow:0 no overflow" << endl;
    //Receive overflow
    if(value & XIICPS_IXR_RX_OVR_MASK)
        cout << offset << "Receive overflow:1 This bit is set whenever FIFO is full and a newbyte is received. The new byte is notacknowledged and contents of the FIFO remainsunchanged." << endl;
    else
        cout << offset << "Receive overflow:0 every thing ok" << endl;
    //Monitored slave ready
    if(value & XIICPS_IXR_SLV_RDY_MASK)
        cout << offset << "Monitored slave ready:1 addressed slave returns ACK." << endl;
    else
        cout << offset << "Monitored slave ready:0 no ack returned" << endl;
    //Transfer time out
    if(value & XIICPS_IXR_TO_MASK)
        cout << offset << "Transfer time out:1 I2C sclk line is kept low for longer time" << endl;
    else
        cout << offset << "Transfer time out:0 no time out" << endl;
    //Transfer not acknowledged
    if(value & XIICPS_IXR_NACK_MASK)
        cout << offset << "Transfer not acknowledged:1 NACK: Slave responds with a NACK or master terminates the transfer before all data is supplied" << endl;
    else
        cout << offset << "Transfer not acknowledged:0 no NACK" << endl;
    //More data
    if(value & XIICPS_IXR_DATA_MASK)
        cout << offset << "More data:1 Data being sent or received" << endl;
    else
        cout << offset << "More data:0 FIFO is empty ?" << endl;
    //Transfer complete
    if(value & XIICPS_IXR_COMP_MASK)
        cout << offset << "Transfer complete:1 transfer is complete" << endl;
    else
        cout << offset << "Transfer complete:0 transfer is NOT complete" << endl;
}
void init_gpio(){
    XGpioPs_Config *GpioConfig;
    GpioConfig = XGpioPs_LookupConfig(XPAR_GPIO0_BASEADDR);
    XGpioPs_CfgInitialize(&Gpio, GpioConfig, GpioConfig->BaseAddr);

    XGpioPs_SetDirectionPin(&Gpio, pin_in, 0);
    XGpioPs_SetDirectionPin(&Gpio, pin_out, 1);


    XGpioPs_SetOutputEnablePin(&Gpio, pin_out, 1);

    //emio
    XGpioPs_SetDirectionPin(&Gpio, pin_out_emio, 1);
    XGpioPs_SetOutputEnablePin(&Gpio, pin_out_emio, 1);
}
void blink(){
    XGpioPs_WritePin(&Gpio, pin_out, 0);
    usleep(500000); // 500ms przerwy
    XGpioPs_WritePin(&Gpio, pin_out, 1);
    usleep(500000); // 500ms przerwy

    XGpioPs_WritePin(&Gpio, pin_out_emio, 0);
    usleep(500000); // 500ms przerwy
    XGpioPs_WritePin(&Gpio, pin_out_emio, 1);
    usleep(500000); // 500ms przerwy


}