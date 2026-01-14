byte SpMaxL=220;
byte SpMaxR=220;

void setup() {
  Serial.begin(9600);
  pinMode(2, OUTPUT);//Set chân in1 của dc A là output
  pinMode(4, OUTPUT);//Set chân in2 của dc A là output
  pinMode(5, OUTPUT);//Set chân in1 của dc B là output
  pinMode(7, OUTPUT);//Set chân in2 của dc B là output
  pinMode(A1, INPUT);//Set chân cảm biến 1 là input
  pinMode(A2, INPUT);//Set chân cảm biến 2 là input
  pinMode(A3, INPUT);//Set chân cảm biến 3 là input
  pinMode(A4, INPUT);//Set chân cảm biến 4 là input
  pinMode(A5, INPUT);//Set chân cảm biến 4 là input

}

void loop() {
  //Tien();
  //Lui();
  //Retrai();
  //Rephai();
  doline();
  //delay (1000);
  //Serial.println (trangThai5CamBien ());
  //delay(1000);
Serial.print(IFSensor(A1));
Serial.print(IFSensor(A2));
Serial.print(IFSensor(A3));
Serial.print(IFSensor(A4));
Serial.print(IFSensor(A5));
}

void doline()
{
  switch (trangThai5CamBien())
  {
    case 200:
      //Tien(SpMaxL,SpMaxR-150);
      Lui(100,100);
      //Rephai();
      break;
    case 0:
      Tien(SpMaxL,SpMaxR);
      break;
    case 1:
      Tien(SpMaxL,SpMaxR-20);
      break;
    case 2:
      Tien(SpMaxL,SpMaxR-40);
      break;
    case 3:
      Tien(SpMaxL,0);
      break;
    case -1:
      Tien(SpMaxL-20,SpMaxR);
      break;
    case -2:
      Tien(SpMaxL-40,SpMaxR);
      break;
    case -3:
      Tien(0,SpMaxR);
      break;
    default:
      digitalWrite(6, 0);
      digitalWrite(7, 0);
      digitalWrite(8, 0);
      digitalWrite(9, 0);
      break;
  }
}
boolean IFSensor (byte PinNumb)
{
  // Có line là 1
  return (!digitalRead (PinNumb));
}

int trangThai5CamBien ()
{
  /*
      Âm là lệch phải
      Dương là lệch trái
      Mức độ lệch giảm tăng dần : 1 2 3
  */
  int sens1 = IFSensor(A1);
  int sens2 = IFSensor(A2);
  int sens3 = IFSensor(A3);
  int sens4 = IFSensor(A4);
  int sens5 = IFSensor(A5);
  switch (lechvach5mat())
  {
    case -3:
      return -3;
      break;
    case -2:
      return -2;
      break;
    case -1:
      return -1;
      break;
    case 0:
      if ( (abs(sens1) + abs(sens2) + abs(sens3) + abs(sens4) + abs(sens5)) == 0)
        return 200;
      else
        return 0;
      break;
    case 1:
      return 1;
      break;
    case 2:
      return 2;
      break;
    case 3:
      return 3;
      break;

  }
}
int lechvach5mat()
{
  /*
      Âm là lệch phải
      Dương là lệch trái
      Mức độ lệch giảm tăng dần : 1 3 2
  */
  int sens1 = IFSensor(A1);
  int sens2 = IFSensor(A2);
  int sens3 = IFSensor(A3);
  int sens4 = IFSensor(A4);
  int sens5 = IFSensor(A5);
  int lechvach = -2 * sens1 - sens2 + sens4 + 2 * sens5;
  switch (lechvach)
  {
    case -3:// cái này là do 2 mắt biên đều chạm vạch
      return -2;
      break;
    case -2:
      return -3;
      break;
    case -1:
      return -1;
      break;
    case 0:
      return 0;
      break;
    case 1:
      return 1;
      break;
    case 2:return 3;
      break;
    case 3:
      return 2;
      break;

  }

}
void Tien( byte speedL, byte speedR)
{
  analogWrite(3, speedL);
  analogWrite(6, speedR);
  digitalWrite(2, 1);
  digitalWrite(4, 0);
  digitalWrite(5, 1);
  digitalWrite(7, 0);
}
void Retrai()
{
  analogWrite(3, 255);
  analogWrite(6, 255);
  digitalWrite(2, 0);
  digitalWrite(4, 0);
  digitalWrite(5, 1);
  digitalWrite(7, 0);
}
void Rephai()
{
  analogWrite(3, 255);
  analogWrite(6, 255);
  digitalWrite(2, 1);
  digitalWrite(4, 0);
  digitalWrite(5, 0);
  digitalWrite(7, 0);
}
void Lui(byte SpeedL, byte SpeedR)
{
  analogWrite(3, SpeedL);
  analogWrite(6, SpeedR);
  digitalWrite(2, 0);
  digitalWrite(4, 1);
  digitalWrite(5, 0);
  digitalWrite(7, 1);
}
