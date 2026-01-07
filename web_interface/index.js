function sendCommand(command) {
    let xhr = new XMLHttpRequest();
    xhr.open("GET", `/command?cmd=${command}`, true);
    xhr.send();
}

function getObstacleStatus() {
    let xhr = new XMLHttpRequest();
    xhr.onreadystatechange = function() {
        if (xhr.readyState === 4 && xhr.status === 200) {
            let status = xhr.responseText;
            console.log(status);
            document.getElementById("statusText").innerHTML = "Status: " + status;
            updateSensorStatus(status);
        } else if (xhr.readyState === 4) {
            console.error("Error with XHR Request");
        }
    }
    xhr.open("GET", "/status", true);
    xhr.send();
}

function updateSensorStatus(status) {
    let leftSensor = document.getElementById("leftSensor");
    let centerSensor = document.getElementById("centerSensor");
    let rightSensor = document.getElementById("rightSensor");

    leftSensor.style.backgroundColor = (status[0] === '1') ? 'red' : 'green';
    centerSensor.style.backgroundColor = (status[1] === '1') ? 'red' : 'green';
    rightSensor.style.backgroundColor = (status[2] === '1') ? 'red' : 'green';
}

window.onload = function() {
    getObstacleStatus();
};

setInterval(getObstacleStatus, 1000);