const express = require('express');
const app = express();
const csv = require('csv-parser');
const fs = require('fs');
const serverAddress = '192.168.42.123'; // Set the server IP address or hostname here


// Endpoint to handle the incoming ID number
app.get('/processQrCode', (req, res) => {
  const id = req.query.id; // Assuming the ID number is passed as a query parameter

  // Read the CSV file and search for the corresponding row
  fs.createReadStream('data.csv')
    .pipe(csv())
    .on('data', (row) => {
      if (row.id === id) {
        // Handle the logic based on the row information
        const action = row.action; // Assuming the action to be taken is in the 'action' column

        // Send the response back to the ESP32
        console.log(`Action detected : ${action}`);
        res.send(action);
        return;
      }
    })
    .on('end', () => {
      // If no matching ID is found in the CSV file, send an appropriate response
      console.log(`ID not found`)
      res.send('ID not found');
    });
});

// Start the server
const port = 3000; // Set the desired port number
app.listen(port, serverAddress, () => {
  console.log(`Server is running on port ${port}`);
});


//to run the server:
//node server.js
