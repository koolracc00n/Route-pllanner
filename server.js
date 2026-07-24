const express = require("express");
const cors = require("cors");
const { spawn } = require("child_process");

const app = express();

app.use(cors());
app.use(express.json());

app.post("/route", (req, res) => {

    const {
        nodes,
        edges,
        source,
        destination
    } = req.body;

    let input = "";

    // Nodes
    input += nodes.length + "\n";

    nodes.forEach(n => {
        input += `${n.name} ${n.x} ${n.y}\n`;
    });

    // Edges
    input += edges.length + "\n";

    edges.forEach(e => {
        input += `${e.u} ${e.v} ${e.w}\n`;
    });

    // Source Destination
    input += `${source.trim()} ${destination.trim()}\n`;

    console.log("INPUT SENT TO CPP:");
    console.log(input);

    // Run C++ exe
    const cpp = spawn("./app.exe");

    let output = "";

    cpp.stdin.write(input);
    cpp.stdin.end();

    cpp.stdout.on("data", (data) => {
        output += data.toString();
    });

    cpp.stderr.on("data", (data) => {
        console.log("CPP ERROR:");
        console.log(data.toString());
    });

    cpp.on("close", () => {

        console.log("CPP OUTPUT:");
        console.log(output);

        res.send(output.trim());
    });
});

app.listen(3000, () => {
    console.log(
        "Server running on http://localhost:3000"
    );
});