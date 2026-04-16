<?php
$conn = new mysqli("localhost", "root", "", "air_monitor");

if ($conn->connect_error) {
    die("Connection failed: " . $conn->connect_error);
}

$temp = isset($_GET['temp']) ? floatval($_GET['temp']) : 0;
$hum  = isset($_GET['hum'])  ? floatval($_GET['hum'])  : 0;
$gas  = isset($_GET['gas'])  ? intval($_GET['gas'])    : 0;

// ===== Hitung status otomatis =====
if ($gas < 200) {
    $status = "Good";
} elseif ($gas < 400) {
    $penalty = 0;
    if ($temp < 24 || $temp > 32) $penalty++;
    if ($hum < 40  || $hum  > 60) $penalty++;
    $status = ($penalty >= 1) ? "Unhealthy" : "Moderate";
} else {
    $status = "Unhealthy";
}

// ===== Prepared statement (aman dari SQL injection) =====
$stmt = $conn->prepare(
    "INSERT INTO sensor_data (temperature, humidity, gas, status, created_at)
     VALUES (?, ?, ?, ?, NOW())"
);
$stmt->bind_param("ddis", $temp, $hum, $gas, $status);
$stmt->execute();
$stmt->close();
$conn->close();

echo json_encode(["ok" => true, "status" => $status]);
?>