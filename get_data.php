<?php
header("Access-Control-Allow-Origin: *");
header("Content-Type: application/json");

$conn = new mysqli("localhost", "root", "", "air_monitor");

if ($conn->connect_error) {
    http_response_code(500);
    echo json_encode(["error" => "DB connection failed"]);
    exit;
}

$result = $conn->query(
    "SELECT id, temperature, humidity, gas, status,
            DATE_FORMAT(created_at, '%d %b %Y %H:%i:%s') AS created_at
     FROM sensor_data
     ORDER BY id DESC
     LIMIT 50"
);

$data = [];
while ($row = $result->fetch_assoc()) {
    $data[] = $row;
}

echo json_encode($data);
$conn->close();
?>