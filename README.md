# IoT Noise Monitoring System — HackSureste 2018

IoT-based noise monitoring system built during HackSureste (March 2018), a regional hackathon in Southeast Mexico. The system measured ambient sound levels using distributed sensor nodes and automatically sent notifications to authorities when pre-set thresholds were exceeded. The motivation was public health: prolonged exposure to high noise levels causes hearing damage that typically only manifests decades later, and automated enforcement of noise ordinances is a practical way to address it.

## Context
- **Date:** March 2018
- **Institution:** HackSureste (regional hackathon, hosted at Instituto Tecnologico de Merida)
- **Type:** Hackathon Project
- **Team:** Collaborative — another team member set up the MQTT server

## What It Does
Distributed IoT sensor nodes connect to a central MQTT broker. Each node reads an analog sensor (microphone, temperature, etc.), processes the data, and publishes readings to a shared MQTT topic (`/hacksureste/sensor`). A separate server (built by another team member) aggregates the data, checks thresholds, and triggers notifications with geolocation data to identify where the noise violation occurred.

This repository contains the ESP8266/ESP32 firmware for the sensor nodes and supporting utilities developed during the hackathon.

## Hardware Components

| Component | Purpose |
|-----------|---------|
| ESP8266 (NodeMCU) | WiFi-enabled microcontroller for MQTT sensor nodes |
| ESP32 | WiFi-enabled microcontroller for HTTP sensor nodes and web server test |
| Analog microphone module | Sound level measurement (A0) |
| TH02 temperature/humidity sensor | Ambient condition monitoring (I2C) |

## Tech Stack
- Arduino IDE (ESP8266 / ESP32)
- MQTT (PubSubClient library) via public broker
- HTTP GET to custom API server (port 8083)
- Google Geolocation API (WiFi-based positioning)

## How to Run
Each `.ino` file is a standalone sketch. Configure WiFi credentials and server addresses (marked as placeholders), then upload to the corresponding board via Arduino IDE.

## Files

| File | Board | What it does |
|------|-------|-------------|
| `mqtt-sound-sensor.ino` | ESP8266 | Reads microphone (A0), samples 10,000 readings, calculates dB level using `20*log10((V^2)/0.775)-30`, publishes to MQTT topic `/hacksureste/sensor` |
| `mqtt-temperature-sensor.ino` | ESP8266 | Reads analog temperature sensor (A0), averages 10,000 samples, publishes to MQTT topic `/hacksureste/sensor` |
| `wifi-geolocation.ino` | ESP8266 | Scans surrounding WiFi networks, queries Google Geolocation API, returns latitude/longitude/accuracy for the node's position |
| `http-th02-sensor.ino` | ESP32 | Reads TH02 temperature and humidity via I2C, sends readings to team's HTTP API server every 60 seconds |
| `http-server-test.ino` | ESP32 | Sends dummy incrementing data to the team's API server to verify the endpoint is receiving correctly |
| `esp32-webserver-test.ino` | ESP32 | Runs a local web server on port 80 with an HTML page to toggle GPIO 2 ON/OFF. Used to test ESP32 WiFi connectivity |
