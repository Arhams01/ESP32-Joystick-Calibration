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


const simulatedData = {
    type: "joystick",
    rawX: 3000,
    rawY: 1894,
    normalizedX: 49.05,
    normalizedY: 0
};

const simulatedCalibration = {
    type: "calibration",
    centreX: 1891.33,
    centreY: 1893.26,
    dx: 54.67,
    dy: 54.74,
    valid: true
};

function inRange(value, max, min) {
    return Number.isFinite(value) &&
        value >= min &&
        value <= max;
}

function startSimulation() {
    connectionStatus.textContent = "Simulation Mode";
    connectionStatus.style.color = "var(--accent)";
    connectBtn.disabled = true;
    simulationBtn.disabled = true;
    disconnectBtn.disabled = false;
    processMessage(JSON.stringify(simulatedCalibration));
    processMessage(JSON.stringify(simulatedData));
    console.log("Simulation Started");
}

function disconnect() {
    connectionStatus.textContent = "Disconnected";
    connectionStatus.style.color = "var(--error)";
    connectBtn.disabled = false;
    disconnectBtn.disabled = true;
    simulationBtn.disabled = false;
    exportBtn.disabled = true;
    rawX.textContent = "-";
    rawY.textContent = "-";
    normalizedX.textContent = "-";
    normalizedY.textContent = "-";
    console.log("Disconnected");
    centreX.textContent = "-";
    centreY.textContent = "-";
    deadzoneX.textContent = "-";
    deadzoneY.textContent = "-";
    calibrationValid.textContent = "Pending";
    calibrationValid.style.color = "var(--text-primary)";
}


function updateReadings(data) {
    rawX.textContent = data.rawX;
    rawY.textContent = data.rawY;
    normalizedX.textContent = data.normalizedX.toFixed(2);
    normalizedY.textContent = data.normalizedY.toFixed(2);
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
                inRange(data.rawX,4095,0)&&
                inRange(data.rawY,4095,0)&&
                inRange(data.normalizedX,100,-100)&&
                inRange(data.normalizedY,100,-100)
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

simulationBtn.addEventListener("click", startSimulation);
disconnectBtn.addEventListener("click", disconnect);