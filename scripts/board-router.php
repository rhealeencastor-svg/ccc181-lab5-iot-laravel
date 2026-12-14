<?php

// Only the expected sensor may submit readings on the Wi-Fi interface.
// Laravel still validates its bearer token and measurements.
if (PHP_SAPI !== 'cli-server'
    || ($_SERVER['REMOTE_ADDR'] ?? '') !== getenv('LAB5_BOARD_IP')
    || ($_SERVER['REQUEST_METHOD'] ?? '') !== 'POST'
    || ($_SERVER['REQUEST_URI'] ?? '') !== '/api/iot/readings') {
    http_response_code(404);
    exit;
}

$_SERVER['SCRIPT_NAME'] = '/index.php';
$_SERVER['SCRIPT_FILENAME'] = realpath(__DIR__.'/../public/index.php');
unset($_SERVER['PATH_INFO']);
require $_SERVER['SCRIPT_FILENAME'];
