
// ==========================================
// 1. MAP INITIALIZATION
// ==========================================

const map = L.map("map").setView([31.2, 29.9], 6);

// OpenStreetMap tiles
L.tileLayer("https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png", {
    attribution: '&copy; OpenStreetMap contributors'
}).addTo(map);

// Layer for request markers
const markersLayer = L.layerGroup().addTo(map);

// Prevent automatic zoom from overriding user zoom
let mapAutoZoomDone = false;


// ==========================================
// 2. SYSTEM STATUS
// ==========================================

async function loadSystemStatus() {

    try {

        const response = await fetch("/api/status");
        const data = await response.json();

        document.getElementById("system-status").textContent =
            data.system + " - " + data.status;

    } catch (error) {

        document.getElementById("system-status").textContent =
            "CONNECTION ERROR";

    }
}


// ==========================================
// 3. GPS COORDINATES EXTRACTION
// ==========================================

function extractCoordinates(data) {

    if (!data || data === "NO_GPS") {
        return null;
    }

    const latMatch = data.match(/LAT:\s*(-?\d+\.?\d*)/);
    const lonMatch = data.match(/LON:\s*(-?\d+\.?\d*)/);

    if (!latMatch || !lonMatch) {
        return null;
    }

    const lat = parseFloat(latMatch[1]);
    const lon = parseFloat(lonMatch[1]);

    if (
        !Number.isFinite(lat) ||
        !Number.isFinite(lon) ||
        lat < -90 || lat > 90 ||
        lon < -180 || lon > 180
    ) {
        return null;
    }

    return {
        lat: lat,
        lon: lon
    };

}


// ==========================================
// 4. MAP MARKERS
// ==========================================

function updateMap(requests) {

    // Remove old markers
    markersLayer.clearLayers();

    const locations = [];

    requests.forEach(request => {

        const coordinates = extractCoordinates(request.data);

        // Skip requests without GPS
        if (!coordinates) {
            return;
        }

        let markerColor = "#22c55e";

        if (request.type === "EMERGENCY") {

            markerColor = "#ef4444";

        } else if (request.type === "HELP") {

            markerColor = "#f59e0b";

        }

        const marker = L.circleMarker(
            [coordinates.lat, coordinates.lon],
            {
                radius: 9,
                color: markerColor,
                fillColor: markerColor,
                fillOpacity: 0.85,
                weight: 2
            }
        );

        marker.bindPopup(`
            <strong>${request.type}</strong>
            <br>
            Request ID: ${request.id}
            <br>
            Latitude: ${coordinates.lat}
            <br>
            Longitude: ${coordinates.lon}
        `);

        marker.addTo(markersLayer);

        locations.push([
            coordinates.lat,
            coordinates.lon
        ]);

    });


    // Auto zoom only once
    if (locations.length > 0 && !mapAutoZoomDone) {

        const bounds = L.latLngBounds(locations);

        map.fitBounds(bounds, {
            padding: [50, 50],
            maxZoom: 14
        });

        mapAutoZoomDone = true;

    }

}


// ==========================================
// 5. LOAD REQUESTS
// ==========================================

async function loadRequests() {

    try {

        const response = await fetch("/api/requests");
        const requests = await response.json();


        // Statistics
        document.getElementById("total-requests").textContent =
            requests.length;

        const emergency = requests.filter(
            r => r.type === "EMERGENCY"
        );

        const help = requests.filter(
            r => r.type === "HELP"
        );

        const normal = requests.filter(
            r => r.type === "NORMAL"
        );


        document.getElementById("emergency-count").textContent =
            emergency.length;

        document.getElementById("help-count").textContent =
            help.length;

        document.getElementById("normal-count").textContent =
            normal.length;


        // ==================================
        // REQUESTS TABLE
        // ==================================

        const table = document.getElementById("requests-table");

        if (requests.length === 0) {

            table.innerHTML = `
                <tr>
                    <td colspan="4" class="empty-state">
                        Waiting for incoming requests...
                    </td>
                </tr>
            `;

        } else {

            table.innerHTML = requests.slice().reverse().map(request => {

                const typeClass = {
                    EMERGENCY: "type-emergency",
                    HELP: "type-help",
                    NORMAL: "type-normal"
                }[request.type] || "";

                return `
                    <tr>

                        <td>${request.id}</td>

                        <td>
                            <span class="type-badge ${typeClass}">
                                ${request.type}
                            </span>
                        </td>

                        <td>${request.data}</td>

                        <td>RECEIVED</td>

                    </tr>
                `;

            }).join("");

        }


        // ==================================
        // EMERGENCY CENTER
        // ==================================

        const emergencyList =
            document.getElementById("emergency-list");

        if (emergency.length === 0) {

            emergencyList.innerHTML = `
                <div class="no-emergency">

                    <div class="no-emergency-icon">✓</div>

                    <h3>No Active Emergencies</h3>

                    <p>
                        The system is waiting for emergency alerts.
                    </p>

                </div>
            `;

        } else {

            emergencyList.innerHTML = emergency.map(request => `

                <div class="activity-item">

                    Emergency Request: ${request.id}

                    <small>${request.data}</small>

                </div>

            `).join("");

        }


        // ==================================
        // RECENT ACTIVITY
        // ==================================

        const activity = document.getElementById("activity-list");

        if (requests.length === 0) {

            activity.innerHTML = `
                <p class="empty-state">
                    No activity recorded yet.
                </p>
            `;

        } else {

            activity.innerHTML = requests.slice().reverse().map(request => `

                <div class="activity-item">

                    ${request.type} - Request ${request.id}

                    <small>${request.data}</small>

                </div>

            `).join("");

        }


        // ==================================
        // UPDATE MAP
        // ==================================

        updateMap(requests);

    } catch (error) {

        console.error("Dashboard Error:", error);

    }

}


// ==========================================
// 6. DASHBOARD REFRESH
// ==========================================

async function refreshDashboard() {

    await loadSystemStatus();

    await loadRequests();

}


// Initial load
refreshDashboard();


// Refresh every 3 seconds
setInterval(refreshDashboard, 3000);
