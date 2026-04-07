const express = require("express");
const fs = require("fs");
const multer = require("multer");
const path = require("path");
const cors = require("cors");
const { exec } = require("child_process");

const app = express();
app.use(cors());
app.use(express.json());
app.use(express.static("public"));

// Database File Paths
const LOST_FILE = path.join(__dirname, "lost.txt");
const FOUND_FILE = path.join(__dirname, "found.txt");
const MATCH_FILE = path.join(__dirname, "matches.txt");

// Image Upload Setup
const storage = multer.diskStorage({
  destination: (req, file, cb) => cb(null, "public/uploads"),
  filename: (req, file, cb) => cb(null, Date.now() + path.extname(file.originalname))
});
const upload = multer({ storage });

/////////////////////////////////////////////////////
// 1. STUDENT REPORTING (Existing)
/////////////////////////////////////////////////////
app.post("/reportLost", upload.single("photo"), (req, res) => {
  const { name, regno, item, category, location, description, date } = req.body;
  const image = req.file ? req.file.filename : "no-image";
  const line = `${name}|${regno}|${item}|${category}|${location}|${description}|${date}|${image}\n`;
  fs.appendFileSync(LOST_FILE, line);
  res.json({ message: "Lost item reported!" });
});

// Used by browse.html
app.get("/items", (req, res) => {
  if (!fs.existsSync(LOST_FILE)) return res.json([]);
  const data = fs.readFileSync(LOST_FILE, "utf-8").trim();
  if (!data) return res.json([]);
  const items = data.split("\n").map(line => {
    const [name, regno, item, category, location, description, date, image] = line.split("|");
    return { name, regno, item, category, location, description, date, image };
  });
  res.json(items);
});

/////////////////////////////////////////////////////
// 2. ADMIN DASHBOARD CONNECTIVITY
/////////////////////////////////////////////////////

// Get Statistics (Lost Count)
app.get("/getLostItems", (req, res) => {
  if (!fs.existsSync(LOST_FILE)) return res.json([]);
  const lines = fs.readFileSync(LOST_FILE, "utf-8").trim().split("\n");
  res.json(lines[0] === "" ? [] : lines);
});

// Get Statistics (Found Count)
app.get("/getFoundItems", (req, res) => {
  if (!fs.existsSync(FOUND_FILE)) return res.json([]);
  const lines = fs.readFileSync(FOUND_FILE, "utf-8").trim().split("\n");
  res.json(lines[0] === "" ? [] : lines);
});

// Get Statistics (Match History)
app.get("/getMatches", (req, res) => {
  if (!fs.existsSync(MATCH_FILE)) return res.json([]);
  const data = fs.readFileSync(MATCH_FILE, "utf-8").trim();
  res.json(data ? data.split("\n") : []);
});

// Admin logs a found item
app.post("/addFoundItem", (req, res) => {
  const { itemName, category, location, description, foundDate, photoPath } = req.body;
  // Format: name|regNo|itemName|category|location|desc|date|image
  // Admin logs usually use "OFFICE" as the name/regNo
  const line = `OFFICE|ADMIN|${itemName}|${category}|${location}|${description}|${foundDate}|${photoPath}\n`;
  fs.appendFileSync(FOUND_FILE, line);
  res.json({ message: "Found item added to inventory" });
});

/////////////////////////////////////////////////////
// 3. MATCHING ENGINE (C++) EXECUTION
/////////////////////////////////////////////////////
app.get("/runMatching", (req, res) => {
  // Executes your compiled match.cpp
  // On Windows use "match_logic.exe", on Mac/Linux use "./match_logic"
  const command = process.platform === "win32" ? "match_logic.exe" : "./match_logic";
  
  exec(command, (error, stdout, stderr) => {
    if (error) {
      console.error(error);
      return res.status(500).json({ message: "Matching Engine failed to run." });
    }
    res.json({ message: "Matching complete! Database updated." });
  });
});

app.listen(5000, () => console.log("Integrated Server running on http://localhost:5000"));