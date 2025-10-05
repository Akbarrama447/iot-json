<?php
$servername = "localhost";
$username = "root";
$password = "";
$dbname = "esiot_db";

$conn = new mysqli($servername, $username, $password, $dbname);
if ($conn->connect_error) {
  die("Koneksi gagal: " . $conn->connect_error);
}

// Ambil data dari URL
$idSensor = $_GET['id'];
$nilaiData = $_GET['nilai'];

// SQL untuk memasukkan data baru
$sql = "INSERT INTO data (idSensor, tglData, nilaiData) VALUES (" . intval($idSensor) . ", NOW(), " . floatval($nilaiData) . ")";

if ($conn->query($sql) === TRUE) {
  echo "Data sensor berhasil disimpan";
} else {
  echo "Error: " . $sql . "<br>" . $conn->error;
}

$conn->close();
?>