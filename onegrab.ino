#include <SoftwareSerial.h>
SoftwareSerial mySerial(2, 3);  //D2: TX D3: RX
//new
SoftwareSerial mySerial2(11, 12); // RX, TX;
// 定义一个结构体来存储解析后的数据
struct ObjectData {
 String label;
 float score;
 int x;
 int y;
 int width;
 int height;
};


String receivedData = ""; // 用于存储接收到的整行数据
ObjectData objectData;    // 创建一个ObjectData结构体的实例
//new


#define GET_LOW_BYTE(A) (uint8_t)((A))
//宏函数 获得A的低八位
#define GET_HIGH_BYTE(A) (uint8_t)((A) >> 8)
//宏函数 获得A的高八位
#define BYTE_TO_HW(A, B) ((((uint16_t)(A)) << 8) | (uint8_t)(B))
//宏函数 以A为高八位 B为低八位 合并为16位整形


#define LOBOT_SERVO_FRAME_HEADER 0x55
#define LOBOT_SERVO_MOVE_TIME_WRITE 1
#define LOBOT_SERVO_MOVE_TIME_READ 2
#define LOBOT_SERVO_MOVE_TIME_WAIT_WRITE 7
#define LOBOT_SERVO_MOVE_TIME_WAIT_READ 8
#define LOBOT_SERVO_MOVE_START 11
#define LOBOT_SERVO_MOVE_STOP 12
#define LOBOT_SERVO_ID_WRITE 13
#define LOBOT_SERVO_ID_READ 14
#define LOBOT_SERVO_ANGLE_OFFSET_ADJUST 17
#define LOBOT_SERVO_ANGLE_OFFSET_WRITE 18
#define LOBOT_SERVO_ANGLE_OFFSET_READ 19
#define LOBOT_SERVO_ANGLE_LIMIT_WRITE 20
#define LOBOT_SERVO_ANGLE_LIMIT_READ 21
#define LOBOT_SERVO_VIN_LIMIT_WRITE 22
#define LOBOT_SERVO_VIN_LIMIT_READ 23
#define LOBOT_SERVO_TEMP_MAX_LIMIT_WRITE 24
#define LOBOT_SERVO_TEMP_MAX_LIMIT_READ 25
#define LOBOT_SERVO_TEMP_READ 26
#define LOBOT_SERVO_VIN_READ 27
#define LOBOT_SERVO_POS_READ 28
#define LOBOT_SERVO_OR_MOTOR_MODE_WRITE 29
#define LOBOT_SERVO_OR_MOTOR_MODE_READ 30
#define LOBOT_SERVO_LOAD_OR_UNLOAD_WRITE 31
#define LOBOT_SERVO_LOAD_OR_UNLOAD_READ 32
#define LOBOT_SERVO_LED_CTRL_WRITE 33
#define LOBOT_SERVO_LED_CTRL_READ 34
#define LOBOT_SERVO_LED_ERROR_WRITE 35
#define LOBOT_SERVO_LED_ERROR_READ 36


#define ID1 4
#define ID2 3
#define ID3 2
#define ID4 1
#define ID5 0


//#define LOBOT_DEBUG 1  /*调试是用，打印调试数据*/


byte LobotCheckSum(byte buf[]) {
 byte i;
 uint16_t temp = 0;
 for (i = 2; i < buf[3] + 2; i++) {
   temp += buf[i];
 }
 temp = ~temp;
 i = (byte)temp;
 return i;
}


void LobotSerialServoMove(SoftwareSerial &SerialX, uint8_t id, int16_t position, uint16_t time) {
 byte buf[10];
 if (position < 0)
   position = 0;
 if (position > 1000)
   position = 1000;
 buf[0] = buf[1] = LOBOT_SERVO_FRAME_HEADER;
 buf[2] = id;
 buf[3] = 7;
 buf[4] = LOBOT_SERVO_MOVE_TIME_WRITE;
 buf[5] = GET_LOW_BYTE(position);
 buf[6] = GET_HIGH_BYTE(position);
 buf[7] = GET_LOW_BYTE(time);
 buf[8] = GET_HIGH_BYTE(time);
 buf[9] = LobotCheckSum(buf);
 SerialX.write(buf, 10);
}


void LobotSerialServoStopMove(SoftwareSerial &SerialX, uint8_t id) {
 byte buf[6];
 buf[0] = buf[1] = LOBOT_SERVO_FRAME_HEADER;
 buf[2] = id;
 buf[3] = 3;
 buf[4] = LOBOT_SERVO_MOVE_STOP;
 buf[5] = LobotCheckSum(buf);
 SerialX.write(buf, 6);
}


void LobotSerialServoSetID(SoftwareSerial &SerialX, uint8_t oldID, uint8_t newID) {
 byte buf[7];
 buf[0] = buf[1] = LOBOT_SERVO_FRAME_HEADER;
 buf[2] = oldID;
 buf[3] = 4;
 buf[4] = LOBOT_SERVO_ID_WRITE;
 buf[5] = newID;
 buf[6] = LobotCheckSum(buf);
 SerialX.write(buf, 7);


#ifdef LOBOT_DEBUG
 Serial.println("LOBOT SERVO ID WRITE");
 int debug_value_i = 0;
 for (debug_value_i = 0; debug_value_i < buf[3] + 3; debug_value_i++) {
   Serial.print(buf[debug_value_i], HEX);
   Serial.print(":");
 }
 Serial.println(" ");
#endif
}


void LobotSerialServoSetMode(SoftwareSerial &SerialX, uint8_t id, uint8_t Mode, int16_t Speed) {
 byte buf[10];


 buf[0] = buf[1] = LOBOT_SERVO_FRAME_HEADER;
 buf[2] = id;
 buf[3] = 7;
 buf[4] = LOBOT_SERVO_OR_MOTOR_MODE_WRITE;
 buf[5] = Mode;
 buf[6] = 0;
 buf[7] = GET_LOW_BYTE((uint16_t)Speed);
 buf[8] = GET_HIGH_BYTE((uint16_t)Speed);
 buf[9] = LobotCheckSum(buf);


#ifdef LOBOT_DEBUG
 Serial.println("LOBOT SERVO Set Mode");
 int debug_value_i = 0;
 for (debug_value_i = 0; debug_value_i < buf[3] + 3; debug_value_i++) {
   Serial.print(buf[debug_value_i], HEX);
   Serial.print(":");
 }
 Serial.println(" ");
#endif


 SerialX.write(buf, 10);
}
void LobotSerialServoLoad(SoftwareSerial &SerialX, uint8_t id) {
 byte buf[7];
 buf[0] = buf[1] = LOBOT_SERVO_FRAME_HEADER;
 buf[2] = id;
 buf[3] = 4;
 buf[4] = LOBOT_SERVO_LOAD_OR_UNLOAD_WRITE;
 buf[5] = 1;
 buf[6] = LobotCheckSum(buf);


 SerialX.write(buf, 7);


#ifdef LOBOT_DEBUG
 Serial.println("LOBOT SERVO LOAD WRITE");
 int debug_value_i = 0;
 for (debug_value_i = 0; debug_value_i < buf[3] + 3; debug_value_i++) {
   Serial.print(buf[debug_value_i], HEX);
   Serial.print(":");
 }
 Serial.println(" ");
#endif
}


void LobotSerialServoUnload(SoftwareSerial &SerialX, uint8_t id) {
 byte buf[7];
 buf[0] = buf[1] = LOBOT_SERVO_FRAME_HEADER;
 buf[2] = id;
 buf[3] = 4;
 buf[4] = LOBOT_SERVO_LOAD_OR_UNLOAD_WRITE;
 buf[5] = 0;
 buf[6] = LobotCheckSum(buf);


 SerialX.write(buf, 7);


#ifdef LOBOT_DEBUG
 Serial.println("LOBOT SERVO LOAD WRITE");
 int debug_value_i = 0;
 for (debug_value_i = 0; debug_value_i < buf[3] + 3; debug_value_i++) {
   Serial.print(buf[debug_value_i], HEX);
   Serial.print(":");
 }
 Serial.println(" ");
#endif
}




int LobotSerialServoReceiveHandle(SoftwareSerial &SerialX, byte *ret) {
 bool frameStarted = false;
 bool receiveFinished = false;
 byte frameCount = 0;
 byte dataCount = 0;
 byte dataLength = 2;
 byte rxBuf;
 byte recvBuf[32];
 byte i;


 while (SerialX.available()) {
   rxBuf = SerialX.read();
   delayMicroseconds(100);
   if (!frameStarted) {
     if (rxBuf == LOBOT_SERVO_FRAME_HEADER) {
       frameCount++;
       if (frameCount == 2) {
         frameCount = 0;
         frameStarted = true;
         dataCount = 1;
       }
     } else {
       frameStarted = false;
       dataCount = 0;
       frameCount = 0;
     }
   }
   if (frameStarted) {
     recvBuf[dataCount] = (uint8_t)rxBuf;
     if (dataCount == 3) {
       dataLength = recvBuf[dataCount];
       if (dataLength < 3 || dataCount > 7) {
         dataLength = 2;
         frameStarted = false;
       }
     }
     dataCount++;
     if (dataCount == dataLength + 3) {


#ifdef LOBOT_DEBUG
       Serial.print("RECEIVE DATA:");
       for (i = 0; i < dataCount; i++) {
         Serial.print(recvBuf[i], HEX);
         Serial.print(":");
       }
       Serial.println(" ");
#endif


       if (LobotCheckSum(recvBuf) == recvBuf[dataCount - 1]) {


#ifdef LOBOT_DEBUG
         Serial.println("Check SUM OK!!");
         Serial.println("");
#endif


         frameStarted = false;
         memcpy(ret, recvBuf + 4, dataLength);
         return 1;
       }
       return -1;
     }
   }
 }
}




int LobotSerialServoReadPosition(SoftwareSerial &SerialX, uint8_t id) {
 int count = 10000;
 int ret;
 byte buf[6];


 buf[0] = buf[1] = LOBOT_SERVO_FRAME_HEADER;
 buf[2] = id;
 buf[3] = 3;
 buf[4] = LOBOT_SERVO_POS_READ;
 buf[5] = LobotCheckSum(buf);


#ifdef LOBOT_DEBUG
 Serial.println("LOBOT SERVO Pos READ");
 int debug_value_i = 0;
 for (debug_value_i = 0; debug_value_i < buf[3] + 3; debug_value_i++) {
   Serial.print(buf[debug_value_i], HEX);
   Serial.print(":");
 }
 Serial.println(" ");
#endif


 while (SerialX.available())
   SerialX.read();


 SerialX.write(buf, 6);


 while (!SerialX.available()) {
   count -= 1;
   if (count < 0)
     return -2048;
 }


 if (LobotSerialServoReceiveHandle(SerialX, buf) > 0)
   ret = (int16_t)BYTE_TO_HW(buf[2], buf[1]);
 else
   ret = -2048;


#ifdef LOBOT_DEBUG
 Serial.println(ret);
#endif
 return ret;
}
int LobotSerialServoReadVin(SoftwareSerial &SerialX, uint8_t id) {
 int count = 10000;
 int ret;
 byte buf[6];


 buf[0] = buf[1] = LOBOT_SERVO_FRAME_HEADER;
 buf[2] = id;
 buf[3] = 3;
 buf[4] = LOBOT_SERVO_VIN_READ;
 buf[5] = LobotCheckSum(buf);


#ifdef LOBOT_DEBUG
 Serial.println("LOBOT SERVO VIN READ");
 int debug_value_i = 0;
 for (debug_value_i = 0; debug_value_i < buf[3] + 3; debug_value_i++) {
   Serial.print(buf[debug_value_i], HEX);
   Serial.print(":");
 }
 Serial.println(" ");
#endif


 while (SerialX.available())
   SerialX.read();


 SerialX.write(buf, 6);


 while (!SerialX.available()) {
   count -= 1;
   if (count < 0)
     return -2048;
 }


 if (LobotSerialServoReceiveHandle(SerialX, buf) > 0)
   ret = (int16_t)BYTE_TO_HW(buf[2], buf[1]);
 else
   ret = -2049;


#ifdef LOBOT_DEBUG
 Serial.println(ret);
#endif
 return ret;
}


const int analogInPin0 = A1;  // Analog input pin that the potentiometer is /attached to
const int analogInPin1 = A2;
const int analogInPin2 = A3;
const int analogInPin3 = A4;
const int analogInPin4 = A5;
int sensorValue0 = 0;  // value read from the pot
int sensorValue1 = 0;  // value read from the pot
int sensorValue2 = 0;  // value read from the pot
int sensorValue3 = 0;  // value read from the pot
int sensorValue4 = 0;  // value read from the pot


int outputValue0 = 0;  // value output to the PWM (analog out)
int outputValue1 = 0;  // value output to the PWM (analog out)
int outputValue2 = 0;  // value output to the PWM (analog out)
int outputValue3 = 0;  // value output to the PWM (analog out)
int outputValue4 = 0;  // value output to the PWM (analog out)


const int TrigPin = 10;
const int EchoPin = 9;
float cm;


void setup() {
 // put your setup code here, to run once:
 Serial.begin(115200);
 mySerial.begin(115200);
 mySerial2.begin(115200);
 delay(1000);
 pinMode(TrigPin, OUTPUT);
 pinMode(EchoPin, INPUT);


 LobotSerialServoMove(mySerial, ID1, 1000, 20);  //1串口,2ID,3角度,4时间
 LobotSerialServoMove(mySerial, ID2, 1000, 20);  // 3: mode, 4: speed
 LobotSerialServoMove(mySerial, ID3, 1000, 20);
 LobotSerialServoMove(mySerial, ID4, 1000, 20);
 LobotSerialServoMove(mySerial, ID5, 1000, 20);
}






int flag0 = 0;  //variable for averaging 5 inputs
int flag1 = 0;
int flag2 = 0;
int flag3 = 0;
int flag4 = 0;
int e = 0;
int array0[5] = {};
int array1[5] = {};
int array2[5] = {};
int array3[5] = {};
int array4[5] = {};


int catch_flag;
void loop() {
Serial.print("Distance: ");
Serial.println(cm);
Serial.println("y??");
Serial.println(objectData.label);
Serial.println(catch_flag);
//new
 if (mySerial2.available() > 0) {
   char incomingByte = mySerial2.read();
  
   if (incomingByte == '\n') {
     // 当接收到换行符时，表示整行数据已接收完成
     parseData(receivedData, objectData);
     printObjectData(objectData); // 打印解析后的结构体内容
     receivedData = ""; // 清空字符串以便接收下一行数据
   } else {
     receivedData += incomingByte; // 将接收到的字符追加到字符串中
   }
 }
 // printObjectInfoE();
 //发一个10ms的高脉冲去触发TrigPin
digitalWrite(TrigPin, LOW);
delayMicroseconds(2);
digitalWrite(TrigPin, HIGH);
delayMicroseconds(10);
digitalWrite(TrigPin, LOW);


cm = pulseIn(EchoPin, HIGH) / 58.0; //算成厘米
cm = (int(cm * 100.0)) / 100.0; //保留两位小数
// Serial.print(cm);//单位是厘米
// Serial.println();
delay(100);


if(objectData.label == "Bottle" || objectData.label == "Cup")
{
  catch_flag = 1;
}
if(catch_flag == 1 && cm <= 10)
{
   LobotSerialServoMove(mySerial, ID1, 645, 20);  //1串口,2ID,3角度,4时间
   LobotSerialServoMove(mySerial, ID2, 493, 20);  // 3: mode, 4: speed
   LobotSerialServoMove(mySerial, ID3, 469, 20);
   LobotSerialServoMove(mySerial, ID4, 720, 20);
   LobotSerialServoMove(mySerial, ID5, 700, 20);
   e = 1;
   catch_flag = 0;
   objectData.label = "";
   delay(3000);
     LobotSerialServoMove(mySerial, ID1, 1000, 20);  //1串口,2ID,3角度,4时间
 LobotSerialServoMove(mySerial, ID2, 1000, 20);  // 3: mode, 4: speed
 LobotSerialServoMove(mySerial, ID3, 1000, 20);
 LobotSerialServoMove(mySerial, ID4, 1000, 20);
 LobotSerialServoMove(mySerial, ID5, 1000, 20);
}
}


// 解析数据并存储到结构体中
void parseData(String data, ObjectData &obj) {
 obj.label = getValue(data, ',', 0); // 提取标签 "Bottle"
 obj.score = getValue(data, ',', 1).substring(6).toFloat(); // 提取置信度并转换为浮点数
 obj.x = getValue(data, ',', 2).substring(2).toInt(); // 提取 x 坐标并转换为整数
 obj.y = getValue(data, ',', 3).substring(2).toInt(); // 提取 y 坐标并转换为整数
 obj.width = getValue(data, ',', 4).substring(6).toInt(); // 提取宽度并转换为整数
 obj.height = getValue(data, ',', 5).substring(7).toInt(); // 提取高度并转换为整数
}


// 打印结构体中的数据
void printObjectData(const ObjectData &obj)
{
 Serial.println("Label: " + obj.label);
 Serial.print("Score: "); Serial.println(obj.score, 3);
 Serial.print("x: "); Serial.println(obj.x);
 Serial.print("y: "); Serial.println(obj.y);
 Serial.print("Width: "); Serial.println(obj.width);
 Serial.print("Height: "); Serial.println(obj.height);
}


// 辅助函数：从字符串中提取指定的字段
String getValue(String data, char separator, int index) {
 int found = 0;
 int strIndex[] = {0, -1};
 int maxIndex = data.length() - 1;


 for (int i = 0; i <= maxIndex && found <= index; i++) {
   if (data.charAt(i) == separator || i == maxIndex) {
     found++;
     strIndex[0] = strIndex[1] + 1;
     strIndex[1] = (i == maxIndex) ? i + 1 : i;
   }
 }


 return data.substring(strIndex[0], strIndex[1]);
}


void printObjectInfoE()
{
 //thumb


 if (flag0 < 5) {
   flag0 = flag0 + 1;                         // loop 5 times
   array0[flag0] = analogRead(analogInPin0);  // save angle value into array
 } else {
   flag0 = 0;                                                                       // reset counter
   sensorValue0 = (array0[0] + array0[1] + array0[2] + array0[3] + array0[4]) / 5;  // take average of 5 angles
 }
 outputValue0 = map(sensorValue0, 0, 1023, 11110, 0);  //map(value, fromLow, fromHigh, toLow, toHigh)
 outputValue0 = outputValue0 - 3200;


 //index


 if (flag1 < 5) {
   flag1 = flag1 + 1;
   array1[flag1] = analogRead(analogInPin1);
 } else {
   flag1 = 0;
   sensorValue1 = (array1[0] + array1[1] + array1[2] + array1[3] + array1[4]) / 5;
 }
 outputValue1 = map(sensorValue1, 0, 1023, 11110, 0);
 outputValue1 = outputValue1 - 3200;


 //middle


 if (flag2 < 5) {
   flag2 = flag2 + 1;
   array2[flag2] = analogRead(analogInPin2);
 } else {
   flag2 = 0;
   sensorValue2 = (array2[0] + array2[1] + array2[2] + array2[3] + array2[4]) / 5;
 }
 outputValue2 = map(sensorValue2, 0, 1023, 11110, 0);
 outputValue2 = outputValue2 - 2800;


 //ring


 if (flag3 < 5) {
   flag3 = flag3 + 1;
   array3[flag3] = analogRead(analogInPin3);
 } else {
   flag3 = 0;
   sensorValue3 = (array3[0] + array3[1] + array3[2] + array3[3] + array3[4]) / 5;
 }
 outputValue3 = map(sensorValue3, 0, 1023, 11110, 0);
 outputValue3 = outputValue3 - 3200;
 // Serial.print(outputValue1);
 //pinky


 if (flag4 < 5) {
   flag4 = flag4 + 1;
   array4[flag4] = analogRead(analogInPin4);
 } else {
   flag4 = 0;
   sensorValue4 = (array4[0] + array4[1] + array4[2] + array4[3] + array4[4]) / 5;
 }
 outputValue4 = map(sensorValue4, 0, 1023, 11110, 0);
 outputValue4 = outputValue4 - 3400;


 //Motors move
 LobotSerialServoMove(mySerial, ID1, outputValue0, 20);  //1串口,2ID,3角度,4时间
 LobotSerialServoMove(mySerial, ID2, outputValue1, 20);  // 3: mode, 4: speed
 LobotSerialServoMove(mySerial, ID3, outputValue2, 20);
 LobotSerialServoMove(mySerial, ID4, outputValue3, 20);
 LobotSerialServoMove(mySerial, ID5, outputValue4, 20);


 // Serial.print("thumb:");
 // Serial.print(outputValue0);
 // Serial.print(", index:");
 // Serial.print(outputValue1);
 // Serial.print(", middle:");
 // Serial.print(outputValue2);
 // Serial.print(", ring:");
 // Serial.print(outputValue3);
 // Serial.print(", pinky:");
 // Serial.println(outputValue4);
}



