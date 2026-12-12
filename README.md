# sensor-cli

A simple C++ CLI tool to generate synthetic bionic sensor telemetry and detect hardware anomalies in CSV logs.

## CSV Format

```csv
timestamp_ms,joint_angle,motor_temp,battery_pct,current_ma
10,45.2,41.5,98,1250
20,46.8,41.6,98,1310
30,165.0,89.4,98,9500
```

## Build & Run

```bash
g++ -std=c++17 -O2 *.cpp -o sensor-cli
```

```bash
./sensor-cli generate
./sensor-cli analyze
```

## Next Steps

- [ ] Rewrite in Rust (`sensor-cli-rs`)
