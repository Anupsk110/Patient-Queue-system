from flask import Flask, render_template, request, jsonify
import subprocess

app = Flask(__name__)

QUEUE_EXE = "queue.exe"   # C compiled file (Windows)

@app.route("/")
def index():
    return render_template("index.html")


@app.route("/add", methods=["POST"])
def add_patient():
    name = request.form["name"]
    age = request.form["age"]
    disease = request.form["disease"]
    priority = request.form["priority"]

    result = subprocess.run(
        [QUEUE_EXE, "add", name, age, disease, priority],
        capture_output=True,
        text=True
    )

    return jsonify({"message": result.stdout})


@app.route("/admit", methods=["POST"])
def admit_patient():
    result = subprocess.run(
        [QUEUE_EXE, "admit"],
        capture_output=True,
        text=True
    )

    return jsonify({"message": result.stdout})


@app.route("/display", methods=["GET"])
def display_queue():
    result = subprocess.run(
        [QUEUE_EXE, "display"],
        capture_output=True,
        text=True
    )

    return jsonify({"message": result.stdout})


if __name__ == "__main__":
    app.run(debug=True)
