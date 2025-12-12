# Swiftlet Bird Counter LCD Display

A compact LCD-based counter for swiftlet bird monitoring in traditional swiftlet farms. This repository provides an embedded solution using an ESP32 microcontroller with an I2C LCD display to track bird activity and total counts.

## Why This Repository

Traditional swiftlet farming requires manual counting of birds entering/leaving nests, which is time-consuming and error-prone. This project automates the counting process with:
- Real-time LCD display of bird counts
- Time-stamped data recording
- Simple button interface for manual adjustments
- WiFi connectivity for data synchronization

## Background

Swiftlet farming is a traditional practice in Southeast Asia where birds are raised for their valuable nests. Farmers need to monitor bird activity to:
- Track nest occupancy rates
- Monitor bird health and behavior
- Calculate optimal harvest times

This solution replaces manual counting with an automated system that integrates with existing farm infrastructure.

## Use Cases

1. **Daily Monitoring**: Farmers can view current bird counts and activity patterns
2. **Data Recording**: Automatic logging of bird movements with timestamps
3. **Manual Adjustments**: Button interface allows corrections when needed
4. **Remote Monitoring**: WiFi connectivity enables data access from multiple locations

## Quick Start

1. Install required libraries:
   ```bash
   # Install LiquidCrystal I2C library through Arduino Library Manager
   ```

2. Connect hardware:
   - ESP32 microcontroller
   - 16x2 I2C LCD display (address 0x27)
   - 4 tactile buttons (Prev, Next, Menu/Back, Enter)

3. Upload the firmware to your ESP32

## Detailed Installation and Usage

### Hardware Setup
- Connect LCD to I2C pins (default SDA=21, SCL=22 on ESP32)
- Connect buttons to GPIO pins with pull-up resistors
- Power the system with 5V USB or battery

### Software Configuration
1. Set your WiFi credentials in the code
2. Configure the CEKLOK_ID for your specific farm
3. Adjust button pin assignments if using different GPIO

### Operation
- **Main Screen**: Shows current bird count and time
- **Menu System**: Navigate with Prev/Next buttons, select with Enter
- **Reset Functions**: Clear daily counts or total accumulations
- **WiFi Sync**: Automatically connects to farm network for data backup

## Development Progress

Current features implemented:
- [x] LCD display interface with custom characters
- [x] Button input handling with debouncing
- [x] Time synchronization via API
- [x] Bird count tracking and display
- [x] Menu navigation system
- [x] WiFi connectivity and data sync
- [x] Data reset functionality

## Limitations

This repository does not yet include:
- Automatic bird detection sensors (currently manual counting)
- Mobile app interface
- Cloud data storage integration
- Multi-device synchronization
- Advanced analytics and reporting

## Contributing

Contributions are welcome! Please focus on:
1. Adding automatic bird detection (IR sensors, camera, etc.)
2. Implementing data export functionality
3. Improving WiFi reliability
4. Adding battery level monitoring

## License

This project is licensed under the [Apache License 2.0](LICENSE).

