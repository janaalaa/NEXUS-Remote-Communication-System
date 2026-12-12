\# Phase 06 - Dashboard



\## Overview



This phase introduces the NEXUS web dashboard for monitoring communication requests and displaying their locations.



The dashboard is built using Flask, HTML, CSS, and JavaScript, with Leaflet for map visualization.



Currently, the dashboard uses temporary test data. Real-time ESP32 serial integration is planned for a later stage.



\## Features



\- Dashboard overview and system status.

\- Request statistics for Emergency, Help, and Normal messages.

\- Live Requests table.

\- Emergency Center.

\- Location tracking using Leaflet maps.

\- Recent system activity.

\- Event parser for structured NEXUS serial events.



\## Technologies



\- Python

\- Flask

\- HTML5

\- CSS3

\- JavaScript

\- Leaflet.js

\- PySerial



\## Project Structure



\- `app.py` – Flask backend and API endpoints.

\- `event\_parser.py` – Parses structured NEXUS events.

\- `requirements.txt` – Python dependencies.

\- `templates/index.html` – Dashboard interface.

\- `static/css/style.css` – Dashboard styling.

\- `static/js/dashboard.js` – Dashboard functionality and map updates.



\## Current Status



The dashboard interface and Flask API are implemented and tested with temporary data.



ESP32 serial communication and real-time event integration are not yet completed.

