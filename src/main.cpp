#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL375.h>

#define ADXL375_SCK 13
#define ADXL375_MISO 12
#define ADXL375_MOSI 11
#define ADXL375_CS 10

/* Assign a unique ID to this sensor at the same time */
/* Uncomment following line for default Wire bus      */
Adafruit_ADXL375 accel = Adafruit_ADXL375(12345);

const int dataRate = 800; // Set desired data rate in Hz (3200, 1600, 800, 400, 200, 100, 50, 25)
const bool offsetTrim = false;

void setXLDataRate(Adafruit_ADXL375 accel, int dataRate)
{
  switch(dataRate)
  {
    case 3200:
      accel.setDataRate(ADXL343_DATARATE_3200_HZ);
      break;
    case 1600:
      accel.setDataRate(ADXL343_DATARATE_1600_HZ);
      break;
    case 800:
      accel.setDataRate(ADXL343_DATARATE_800_HZ);
      break;
    case 400:
      accel.setDataRate(ADXL343_DATARATE_400_HZ);
      break;
    case 200 :
      accel.setDataRate(ADXL343_DATARATE_200_HZ);
      break;
    case 100:
      accel.setDataRate(ADXL343_DATARATE_100_HZ);
      break;
    case 50:
      accel.setDataRate(ADXL343_DATARATE_50_HZ);
      break;
    case 25:
      accel.setDataRate(ADXL343_DATARATE_25_HZ);
      break;
    default:
      break;
  } 
}

void displayDataRate(void)
{
  Serial.print  ("Data Rate:    ");

  switch(accel.getDataRate())
  {
    case ADXL343_DATARATE_3200_HZ:
      Serial.print  ("3200 ");
      break;
    case ADXL343_DATARATE_1600_HZ:
      Serial.print  ("1600 ");
      break;
    case ADXL343_DATARATE_800_HZ:
      Serial.print  ("800 ");
      break;
    case ADXL343_DATARATE_400_HZ:
      Serial.print  ("400 ");
      break;
    case ADXL343_DATARATE_200_HZ:
      Serial.print  ("200 ");
      break;
    case ADXL343_DATARATE_100_HZ:
      Serial.print  ("100 ");
      break;
    case ADXL343_DATARATE_50_HZ:
      Serial.print  ("50 ");
      break;
    case ADXL343_DATARATE_25_HZ:
      Serial.print  ("25 ");
      break;
    case ADXL343_DATARATE_12_5_HZ:
      Serial.print  ("12.5 ");
      break;
    case ADXL343_DATARATE_6_25HZ:
      Serial.print  ("6.25 ");
      break;
    case ADXL343_DATARATE_3_13_HZ:
      Serial.print  ("3.13 ");
      break;
    case ADXL343_DATARATE_1_56_HZ:
      Serial.print  ("1.56 ");
      break;
    case ADXL343_DATARATE_0_78_HZ:
      Serial.print  ("0.78 ");
      break;
    case ADXL343_DATARATE_0_39_HZ:
      Serial.print  ("0.39 ");
      break;
    case ADXL343_DATARATE_0_20_HZ:
      Serial.print  ("0.20 ");
      break;
    case ADXL343_DATARATE_0_10_HZ:
      Serial.print  ("0.10 ");
      break;
    default:
      Serial.print  ("???? ");
      break;
  }
  Serial.println(" Hz");
}

void trimOffsets(void)
{
  accel.setTrimOffsets(0, 0, 0);

  Serial.println("Hold accelerometer flat to set offsets to 0, 0, and -1g...");
  delay(1000);

  // Read raw counts and compute trim offsets
  int16_t x = accel.getX();
  int16_t y = accel.getY();
  int16_t z = accel.getZ();

  Serial.print("Raw X: "); Serial.print(x);
  Serial.print("  Y: "); Serial.print(y);
  Serial.print("  Z: "); Serial.print(z);
  Serial.println("  counts");

  // The trim offsets are stored in 8-bit registers where each LSB = 4 counts.
  // For Z we expect ~ +1g -> device typically reads ~ +20 counts at 1g for ADXL375 (49 mg per bit -> ~20 counts).
  // We round by adding 2 before integer division by 4.
  accel.setTrimOffsets( - (x + 2) / 4,
                        - (y + 2) / 4,
                        - (z - 20 + 2) / 4 );

  // Read back the trim offsets and print them
  int8_t ox = 0, oy = 0, oz = 0;
  accel.getTrimOffsets(&ox, &oy, &oz);

  Serial.print("Current trim offsets: ");
  Serial.print(ox); Serial.print(", ");
  Serial.print(oy); Serial.print(", ");
  Serial.println(oz);
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("ADXL375 Test");

  // Initialize I2C with custom pins
  Wire.begin();  // SDA = 18, SCL = 19

  // Initialize the sensor
  if (!accel.begin()) {
    Serial.println("Could not find ADXL375 sensor!");
    while (1);
  }

  Serial.println("ADXL375 found!");

  // Optional: Set data rate
  setXLDataRate(accel, dataRate);

  //Display some basic information on this sensor
  accel.printSensorDetails();
  displayDataRate();
  Serial.println("");

  if(offsetTrim) {trimOffsets();}
}

void loop() {
  sensors_event_t event;
  accel.getEvent(&event);

  Serial.print("X: ");
  Serial.print(event.acceleration.x);

  Serial.print(" Y: ");
  Serial.print(event.acceleration.y);

  Serial.print(" Z: ");
  Serial.print(event.acceleration.z);
  Serial.println(" m/s^2");

  delay(100);
}