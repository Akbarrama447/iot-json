<?php
// Pengaturan Koneksi Database
$servername = "localhost";
$username = "root";
$password = ""; // Sesuaikan jika database Anda memiliki password
$dbname = "esiot_db"; // Sesuaikan dengan nama database Anda

// Membuat koneksi
$conn = new mysqli($servername, $username, $password, $dbname);

// Cek koneksi
if ($conn->connect_error) {
  die("Koneksi gagal: " . $conn->connect_error);
}

// Ambil ID sensor dari URL (contoh: get_status.php?id=13)
$idSensor = $_GET['id'];

$sql = "SELECT statussensor FROM sensor WHERE idSensor = " . intval($idSensor);
$result = $conn->query($sql);

$data = new stdClass();

if ($result->num_rows > 0) {
  // Ambil data dan masukkan ke object
  $row = $result->fetch_assoc();
  $data->statusSensor = $row["statussensor"];
} else {
  // Jika ID tidak ditemukan di database
  $data->statusSensor = "error"; 
}

// Tutup koneksi
$conn->close();

// Ubah object menjadi JSON dan tampilkan sebagai respons
header('Content-Type: application/json');
echo json_encode($data);
?>