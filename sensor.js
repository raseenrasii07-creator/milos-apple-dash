(() => {
  const usb = document.getElementById('usbSensor');
  const ble = document.getElementById('bleSensor');
  const disconnect = document.getElementById('disconnectSensor');
  const status = document.getElementById('sensorStatus');
  const serviceId = 'a9b10001-6f43-4d58-9c23-14a27e8b5100';
  const characteristicId = 'a9b10002-6f43-4d58-9c23-14a27e8b5100';
  let port, reader, device, characteristic, active = false;
  const message = text => { status.textContent = text; };
  function connected() {
    active = true; usb.hidden = true; ble.hidden = true; disconnect.hidden = false;
    message('Connected. Move your hand within 10 cm to jump.');
  }
  function reset() {
    active = false; usb.hidden = false; ble.hidden = false; disconnect.hidden = true;
  }
  function receive(line) {
    if (active && line.trim() === 'JUMP') window.miloJump?.();
  }
  usb.onclick = async () => {
    if (!navigator.serial) { message('USB serial needs a supported desktop browser such as Chrome or Edge.'); return; }
    usb.disabled = ble.disabled = true;
    try {
      port = await navigator.serial.requestPort();
      await port.open({baudRate: 115200});
      connected();
      const decoder = new TextDecoder(); let pending = '';
      reader = port.readable.getReader();
      while (active) {
        const {value, done} = await reader.read();
        if (done) break;
        pending += decoder.decode(value, {stream:true});
        let end;
        while ((end = pending.indexOf('\n')) >= 0) {
          receive(pending.slice(0, end)); pending = pending.slice(end + 1);
        }
        if (pending.length > 1024) pending = '';
      }
    } catch (error) { message('USB connection failed: ' + error.message); }
    finally {
      if (reader) { try { reader.releaseLock(); } catch {} reader = null; }
      if (port) { try { await port.close(); } catch {} port = null; }
      reset(); usb.disabled = ble.disabled = false;
      if (status.textContent.startsWith('Connected.')) message('USB disconnected.');
    }
  };
  ble.onclick = async () => {
    if (!navigator.bluetooth) { message('Bluetooth needs a supported browser such as Chrome on Android or desktop.'); return; }
    usb.disabled = ble.disabled = true;
    try {
      device = await navigator.bluetooth.requestDevice({filters:[{services:[serviceId]}]});
      device.addEventListener('gattserverdisconnected', () => {
        characteristic = null; device = null; reset();
        usb.disabled = ble.disabled = false; message('Bluetooth disconnected.');
      }, {once:true});
      const server = await device.gatt.connect();
      const service = await server.getPrimaryService(serviceId);
      characteristic = await service.getCharacteristic(characteristicId);
      characteristic.addEventListener('characteristicvaluechanged', e => receive(new TextDecoder().decode(e.target.value)));
      await characteristic.startNotifications();
      connected(); usb.disabled = ble.disabled = false;
    } catch (error) {
      if (device?.gatt?.connected) device.gatt.disconnect();
      device = null; characteristic = null; reset(); usb.disabled = ble.disabled = false;
      message('Bluetooth connection failed: ' + error.message);
    }
  };
  disconnect.onclick = async () => {
    active = false;
    if (reader) { try { await reader.cancel(); } catch {} }
    if (device?.gatt?.connected) device.gatt.disconnect();
    reset(); message('Sensor disconnected.');
  };
})();

