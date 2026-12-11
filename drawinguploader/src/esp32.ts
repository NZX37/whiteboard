const ESP32_URL = "http://192.168.4.1";

// Checks that the ESP32's Wi-Fi HTTP server is reachable.
export async function connectESP32(): Promise<void> {
  const response = await fetch(`${ESP32_URL}/status`, {
    method: "GET",
    cache: "no-store"
  });

  if (!response.ok) {
    throw new Error(`ESP32 status check failed (HTTP ${response.status}).`);
  }
}

// Uploads the encoded drawing as raw binary data.
export async function sendToESP32(data: Uint8Array): Promise<void> {
  const body = new ArrayBuffer(data.byteLength);
  new Uint8Array(body).set(data);

  const response = await fetch(`${ESP32_URL}/upload`, {
    method: "POST",
    headers: {
      "Content-Type": "application/octet-stream"
    },
    body
  });

  if (!response.ok) {
    throw new Error(`ESP32 upload failed (HTTP ${response.status}).`);
  }
}
