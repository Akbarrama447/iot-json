<?php
header('Content-Type: application/json');

$servername = "localhost";
$username = "root";
$password = "";
$dbname = "esiot_db";

// Buat object untuk respons JSON
$response = new stdClass();

// Cek apakah data dikirim via POST
if ($_SERVER["REQUEST_METHOD"] == "POST") {
    // Cek apakah data yang dibutuhkan ada
    if (isset($_POST['idsensor']) && isset($_POST['namasensor'])) {
        $conn = new mysqli($servername, $username, $password, $dbname);
        if ($conn->connect_error) {
            $response->status = "error";
            $response->message = "Koneksi database gagal: " . $conn->connect_error;
            echo json_encode($response);
            exit();
        }

        $idSensor = intval($_POST['idsensor']);
        $namaSensor = $_POST['namasensor'];
        $statusSensor = 0; // Status default untuk lampu baru adalah mati (0)

        $sql = "INSERT INTO sensor (idsensor, namasensor, statussensor) VALUES (?, ?, ?)";
        
        $stmt = $conn->prepare($sql);
        $stmt->bind_param("isi", $idSensor, $namaSensor, $statusSensor);

        if ($stmt->execute()) {
            $response->status = "success";
            $response->message = "Lampu '" . $namaSensor . "' berhasil ditambahkan.";
        } else {
            $response->status = "error";
            $response->message = "Gagal menambahkan lampu: " . $stmt->error;
        }
        $stmt->close();
        $conn->close();
    } else {
        $response->status = "error";
        $response->message = "Data 'idsensor' dan 'namasensor' dibutuhkan.";
    }
} else {
    $response->status = "error";
    $response->message = "Metode request salah, gunakan POST.";
}

echo json_encode($response);
?>