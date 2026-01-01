const output = document.getElementById("output");

document.getElementById("patientForm").addEventListener("submit", function(e) {
    e.preventDefault();

    const formData = new FormData(this);
    output.textContent = "⏳ Adding patient...";

    fetch("/add", {
        method: "POST",
        body: formData
    })
    .then(res => res.json())
    .then(data => {
        output.textContent = data.message || "Patient added.";
        this.reset();
    });
});

function admitPatient() {
    output.textContent = "⏳ Admitting patient...";

    fetch("/admit", { method: "POST" })
    .then(res => res.json())
    .then(data => {
        output.textContent = data.message || "Patient admitted.";
    });
}

function displayQueue() {
    output.textContent = "⏳ Fetching waiting list...";

    fetch("/display")
    .then(res => res.json())
    .then(data => {
        output.textContent = data.message || "No data available.";
    });
}
