"use strict";
const connectBtn = document.getElementById("connect-btn");
const disconnectBtn = document.getElementById("disconnect-btn");
const simulationBtn = document.getElementById("simulation-btn");
const connectionStatus = document.getElementById("connection-status");
const rawX = document.getElementById("raw-x");
const rawY = document.getElementById("raw-y");
const normalizedX = document.getElementById("normalized-x");
const normalizedY = document.getElementById("normalized-y");

const centreX = document.getElementById("centre-x");
const centreY = document.getElementById("centre-y");
const deadzoneX = document.getElementById("deadzone-x");
const deadzoneY = document.getElementById("deadzone-y");
const calibrationValid = document.getElementById("calibration-valid");
const exportBtn = document.getElementById("export-btn");

const canvas = document.getElementById("joystick-canvas");
const ctx = canvas.getContext("2d");
const canvasCentreX = canvas.width / 2;
const canvasCentreY = canvas.height / 2;
const GRID_SPACING = 40;
const JOYSTICK_RADIUS = 8;
const SCALE_X = (canvasCentreX - JOYSTICK_RADIUS) / 100;
const SCALE_Y = (canvasCentreY - JOYSTICK_RADIUS) / 100;

let simulationActive = false;
let isDragging = false;
let activePointerId = null;

let connected = false;
let port = null;
const BAUD_RATE = 115200;
let reader = null;
let readPromise = null;

let isDisconnecting = false;

const simulatedCalibration = {
    type: "calibration",
    centreX: 1891.33,
    centreY: 1893.26,
    dx: 54.67,
    dy: 54.74,
    valid: true
};

function inRange(value, min, max) {
    return Number.isFinite(value) &&
        value >= min &&
        value <= max;
}

function startSimulation() {
    simulationActive = true;
    connectionStatus.textContent = "Simulation Mode";
    connectionStatus.style.color = "var(--accent)";
    connectBtn.disabled = true;
    simulationBtn.disabled = true;
    disconnectBtn.disabled = false;
    processMessage(JSON.stringify(simulatedCalibration));
    sendSimulatedReadings(0, 0);
    console.log("Simulation Started");
    canvas.classList.add("simulation-active");
}

async function disconnect(unexpected = false) {

    if (isDisconnecting) {
        return;
    }

    isDisconnecting = true;
    disconnectBtn.disabled = true;
    connected = false;

    try {
        if (reader !== null) {
            try {
                await reader.cancel();
            } catch (error) {
                console.warn("Reader Cancellation:", error.message);
            }
        }

        if (readPromise !== null) {
            try {
                await readPromise;
            } catch (error) {
                console.warn("readPromise Error:", error.message);
            }
        }
        if (port !== null) {
            try {
                await port.close();
                port = null;
            } catch (error) {
                console.warn("Port Closure Error:", error.message);
            }
        }
    } catch (error) {
        connectionStatus.style.color = "var(--error)";
        console.error(error.message);
        disconnectBtn.disabled = false;
    } finally {
        if (unexpected) {
            port = null;
        }

        reader = null;
        readPromise = null;

        resetDashboard(unexpected ? "Connection Lost" : "Disconnected");

        if (port !== null) {
            connectionStatus.textContent = "Disconnection Failed";
            connectBtn.disabled = true;
            simulationBtn.disabled = true;
            disconnectBtn.disabled = false;
        }
        isDisconnecting = false;
    }
}

function resetDashboard(status = "Disconnected") {
    connectBtn.disabled = false;
    disconnectBtn.disabled = true;
    simulationBtn.disabled = false;
    exportBtn.disabled = true;

    rawX.textContent = "-";
    rawY.textContent = "-";
    normalizedX.textContent = "-";
    normalizedY.textContent = "-";

    centreX.textContent = "-";
    centreY.textContent = "-";
    deadzoneX.textContent = "-";
    deadzoneY.textContent = "-";
    calibrationValid.textContent = "Pending";
    calibrationValid.style.color = "var(--text-primary)";
    connectionStatus.textContent = status;
    connectionStatus.style.color = "var(--error)";

    updateJoystickPosition(0, 0);

    simulationActive = false;
    isDragging = false;
    activePointerId = null;
    canvas.classList.remove("simulation-active");
    connected = false;
}

async function handleDisconnect(event) {
    if (event.target !== port) {
        return;
    }

    console.log("ESP32 Physically Disconnected");

    await disconnect(true);
}



async function connecting() {
    try {
        if (!("serial" in navigator)) {
            throw new Error("Web Serial is not supported.");
        }
        console.log("Connecting...");
        connectionStatus.style.color = "var(--accent)";
        connectionStatus.textContent = "Connecting...";
        connectBtn.disabled = true;
        simulationBtn.disabled = true;
        disconnectBtn.disabled = true;
        port = await navigator.serial.requestPort();
        await port.open({
            baudRate: BAUD_RATE
        });
        connected = true;
        readPromise = readSerial();
        connectionStatus.style.color = "var(--success)";
        connectionStatus.textContent = "Connected";
        disconnectBtn.disabled = false;
        console.log("Connected");
    } catch (error) {
        connected = false;
        port = null;
        connectionStatus.style.color = "var(--error)";
        connectionStatus.textContent = error.message;
        simulationBtn.disabled = false;
        connectBtn.disabled = false;
        console.error(error.message);
    } finally {
        console.log("Connection Attempt Complete");
    }
}

async function readSerial() {
    const decoder = new TextDecoder();
    let buffer = "";
    reader = port.readable.getReader();

    try {

        while (connected) {
            const { value, done } = await reader.read();
            if (done) {
                break;
            }
            buffer += decoder.decode(value, { stream: true });
            const lines = buffer.split("\n");
            buffer = lines.pop();

            for (const line of lines) {
                const message = line.trim();
                if (message !== "") {
                    processMessage(message);
                }
            }
        }
    } catch (error) {
        if (connected && !isDisconnecting) {
            console.error("Serial reading error:", error.message);
        }
    } finally {
        reader.releaseLock();
        reader = null;
        console.log("Reader Released")
    }
}

function updateReadings(data) {
    rawX.textContent = data.rawX;
    rawY.textContent = data.rawY;
    normalizedX.textContent = data.normalizedX.toFixed(2);
    normalizedY.textContent = data.normalizedY.toFixed(2);
    updateJoystickPosition(data.normalizedX, data.normalizedY);
}

function updateCalibration(data) {
    centreX.textContent = data.centreX.toFixed(2);
    centreY.textContent = data.centreY.toFixed(2);
    deadzoneX.textContent = data.dx.toFixed(2);
    deadzoneY.textContent = data.dy.toFixed(2);
    exportBtn.disabled = !data.valid;
    calibrationValid.textContent = data.valid ? "Valid" : "Invalid";
    if (data.valid) {
        calibrationValid.style.color = "var(--success)";
    } else {
        calibrationValid.style.color = "var(--error)";
    }

}

function processMessage(message) {
    message = message.trim();

    if (!message.startsWith("{")) {
        console.debug("Non-JSON serial Data:", message);
        return;
    }

    let data;
    try {
        data = JSON.parse(message);
    } catch (error) {
        console.warn("Invalid JSON received: ", message);
        return;
    }

    if (data === null || typeof data !== "object" || Array.isArray(data)) {
        console.warn("Invalid message structure");
        return;
    }

    switch (data.type) {

        case "joystick":
            if (
                inRange(data.rawX, 0, 4095) &&
                inRange(data.rawY, 0, 4095) &&
                inRange(data.normalizedX, -100, 100) &&
                inRange(data.normalizedY, -100, 100)
            ) {
                updateReadings(data);
            } else {
                console.warn("Invalid joystick data");
            }

            break;
        case "calibration":
            if (Number.isFinite(data.centreX) &&
                Number.isFinite(data.centreY) &&
                Number.isFinite(data.dx) &&
                Number.isFinite(data.dy) &&
                typeof data.valid === "boolean") {
                updateCalibration(data);
            } else {
                console.warn("Invalid calibration data");
            }
            break;


        case "status":
            if (typeof data.message === "string") {
                console.log(data.message);
            } else {
                console.warn("Invalid status message");
            }
            break;

        default:
            console.warn("Unknown Message Type: ", data.type);
    }
}

function drawGrid() {
    for (let x = 0; x <= canvas.width; x += GRID_SPACING) {
        ctx.beginPath();
        ctx.moveTo(x, 0);
        ctx.lineTo(x, canvas.height);
        ctx.strokeStyle = "#293548";
        ctx.lineWidth = 1;
        ctx.stroke();
    }

    for (let y = 0; y <= canvas.height; y += GRID_SPACING) {
        ctx.beginPath();
        ctx.moveTo(0, y);
        ctx.lineTo(canvas.width, y);
        ctx.strokeStyle = "#293548";
        ctx.lineWidth = 1;
        ctx.stroke();
    }
}

function drawAxis() {
    ctx.beginPath();
    ctx.moveTo(canvasCentreX, 0);
    ctx.lineTo(canvasCentreX, canvas.height);
    ctx.moveTo(0, canvasCentreY);
    ctx.lineTo(canvas.width, canvasCentreY);
    ctx.strokeStyle = "#94A3B8";
    ctx.lineWidth = 2;
    ctx.stroke();
}

function drawJoystick(x, y) {
    ctx.beginPath();
    ctx.arc(
        x,
        y,
        JOYSTICK_RADIUS,
        0,
        2 * Math.PI
    );
    ctx.fillStyle = "#38BDF8";
    ctx.fill();
}

function drawVector(x, y) {
    ctx.save();
    ctx.beginPath();
    ctx.moveTo(canvasCentreX, canvasCentreY);
    ctx.lineTo(x, y);
    ctx.strokeStyle = "#38BDF8";
    ctx.lineWidth = 2;
    ctx.globalAlpha = 0.6;
    ctx.stroke();
    ctx.restore();
}

function renderJoystick(x, y) {
    ctx.clearRect(0, 0, canvas.width, canvas.height);
    drawGrid();
    drawAxis();
    drawVector(x, y);
    drawJoystick(x, y);
}

function updateJoystickPosition(normX, normY) {
    const canvasX = canvasCentreX + SCALE_X * normX;
    const canvasY = canvasCentreY + SCALE_Y * normY;
    renderJoystick(canvasX, canvasY);
}


function clamp(value, min, max) {
    return Math.max(min, Math.min(value, max));
}

function handlePointer(event) {
    const rect = canvas.getBoundingClientRect();
    const mouseX = (event.clientX - rect.left - canvas.clientLeft) * (canvas.width / canvas.clientWidth);
    const mouseY = (event.clientY - rect.top - canvas.clientTop) * (canvas.height / canvas.clientHeight);

    const normX = clamp(((mouseX - canvasCentreX) / SCALE_X), -100, 100);
    const normY = clamp(((mouseY - canvasCentreY) / SCALE_Y), -100, 100);

    sendSimulatedReadings(normX, normY);
}

function startDrag(event) {
    if (!simulationActive || isDragging || event.button !== 0) {
        return;
    }
    isDragging = true;
    activePointerId = event.pointerId;
    canvas.setPointerCapture(activePointerId);
    handlePointer(event);
}

function moveDrag(event) {
    if (!simulationActive || !isDragging || activePointerId !== event.pointerId) {
        return;
    }
    handlePointer(event);
}

function endDrag(event) {
    if (!isDragging || event.pointerId !== activePointerId) {
        return;
    }
    isDragging = false;
    activePointerId = null;
    sendSimulatedReadings(0, 0);
}

function denormalize(norm, centre, deadzone) {
    let rawValue;
    if (norm > 0) {
        rawValue = (norm * (4095 - centre - deadzone)) / 100 + centre + deadzone;
    } else if (norm < 0) {
        rawValue = (norm * (centre - deadzone)) / 100 + centre - deadzone;
    } else {
        rawValue = centre;
    }
    return clamp(Math.round(rawValue), 0, 4095);
}

function sendSimulatedReadings(normX, normY) {
    const simulatedRawX = (denormalize(normX, simulatedCalibration.centreX, simulatedCalibration.dx));
    const simulatedRawY = (denormalize(normY, simulatedCalibration.centreY, simulatedCalibration.dy));
    const data = {
        type: "joystick",
        rawX: simulatedRawX,
        rawY: simulatedRawY,
        normalizedX: normX,
        normalizedY: normY
    };
    processMessage(JSON.stringify(data));
}

simulationBtn.addEventListener("click", startSimulation);
disconnectBtn.addEventListener("click", () => disconnect());
connectBtn.addEventListener("click", connecting);
canvas.addEventListener("pointerdown", startDrag);
canvas.addEventListener("pointermove", moveDrag);
canvas.addEventListener("pointerup", endDrag);
canvas.addEventListener("pointercancel", endDrag);
canvas.addEventListener("lostpointercapture", endDrag);
renderJoystick(canvasCentreX, canvasCentreY);
if ("serial" in navigator) {
    navigator.serial.addEventListener("disconnect", handleDisconnect);
}