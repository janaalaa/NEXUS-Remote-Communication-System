
from flask import Flask, jsonify, render_template

app = Flask(__name__)


# ==========================================
# TEMPORARY TEST REQUESTS
# ==========================================

requests_history = [

    {
        "type": "HELP",
        "id": "0001",
        "data": "LAT:30.044420,LON:31.235712"
    },

    {
        "type": "NORMAL",
        "id": "0002",
        "data": "LAT:38.889470,LON:-77.035230"
    },

    {
        "type": "EMERGENCY",
        "id": "0003",
        "data": "LAT:38.889470,LON:-77.035230"
    }

]


# ==========================================
# DASHBOARD HOME
# ==========================================

@app.route("/")
def dashboard():

    return render_template("index.html")


# ==========================================
# REQUESTS API
# ==========================================

@app.route("/api/requests")
def get_requests():

    return jsonify(requests_history)


# ==========================================
# SYSTEM STATUS API
# ==========================================

@app.route("/api/status")
def system_status():

    return jsonify({

        "system": "NEXUS",
        "status": "ONLINE",
        "backend": "RUNNING"

    })


# ==========================================
# RUN SERVER
# ==========================================

if __name__ == "__main__":

    print("[NEXUS] Dashboard Backend Starting...")

    app.run(debug=True)
