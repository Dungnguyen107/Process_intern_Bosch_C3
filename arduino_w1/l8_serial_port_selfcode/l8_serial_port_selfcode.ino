// Yêu cầu: khai báo 3 biến: float pri_press, sec press, unint16_t pri_speed
// set up khai báo timer, interupt, khởi tạo uart baudrate 115200
// Mỗi khi có cờ, gửi 3 biến, sau đó tăng giá trị pri_press lên 10 đơn vị, đọc xong sửa đổi giá trị
// Frame data có dạng 2bytes ID, n bytes data, 1 byte ; 

#include "arduino_serial_lib.h"
#include "arduino_timer_lib.h"

float pri_press = 6543.21, sec_press = 123.45;
uint16_t pri_speed = 10;
char *p_pri_press = (char*)&pri_press;
char *p_sec_press = (char*)&sec_press;
char *p_pri_speed = (char*)&pri_speed;

void setup(){                                    // hàm setup chạy ban đầu
  cli();                                         // tắt interupt để khởi tạo
  onBaseTimer();                                 // khởi tạo bộ đếm timer
  Serial.begin(115200);                         // Khởi tạo uart với baudrate 115200
  sei();                                         // bật interupt
}

void loop(){                                     // vòng lặp chính
  if (F_Working_Cycle){                          // hàm gửi data mỗi khi có cờ
    F_Working_Cycle = false;
    send_num_float (pri_press, "pp");            // xem thư viện include có hàm này, cần truyền 2 tham số vô là biến float và mảng id của biến đó
    send_num_float (sec_press, "sp");            // same
    send_num_u16 (pri_speed, "ps");              // same, doc di
    pri_press += 10;
  }

  if (Serial.available() >= 7)
  {                   // vòng lặp chờ đọc uart gửi
    switch (Serial.read())
    {
      case 'P':
        switch (Serial.read())
        {
          case 'P':
            Serial.readBytes(read_buffer, 4);
            if (Serial.read() == ';'){
              *p_pri_press = read_buffer[3];
              *(p_pri_press + 1) = read_buffer[2];
              *(p_pri_press + 2) = read_buffer[1];
              *(p_pri_press + 3) = read_buffer[0];
            }
            break;
          case 'S':
            Serial.readBytes(read_buffer, 2);
            if (Serial.read() ==';'){
              *p_pri_speed = read_buffer[1];
              *(p_pri_speed + 1) = read_buffer[0];
            }
            break;
        }
        break;
      case 'S':
        switch (Serial.read()){
          case 'P':
            Serial.readBytes(read_buffer, 4);
            if (Serial.read() == ';'){
              *p_sec_press = (char)read_buffer[3];
              *(p_sec_press + 1) = (char)read_buffer[2];
              *(p_sec_press + 2) = (char)read_buffer[1];
              *(p_sec_press + 3) = (char)read_buffer[0];
            }            
            break;
           }
    }
  }
}