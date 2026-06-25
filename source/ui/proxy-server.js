
const express = require('express');
const net = require('net');
const app = express();
const PORT = 3000;

app.use(express.json());

app.use(express.static(__dirname));

app.use((req, res, next) => {
    res.header('Access-Control-Allow-Origin', '*');
    res.header('Access-Control-Allow-Headers', 'Content-Type');
    next();
});

app.post('/api', (req, res) => {
    console.log('📨 Received API request:', req.body);
    
    const client = new net.Socket();
    let responseData = '';
    let responseSent = false;
    
    client.connect(8081, 'localhost', () => {
        console.log('🔗 Connected to C++ server on port 8081');
        const requestString = JSON.stringify(req.body);
        console.log('📤 Sending to C++ server:', requestString);
        client.write(requestString + '\n');
    });
    
    client.on('data', (data) => {
        const chunk = data.toString();
        responseData += chunk;
        console.log('📥 Received data chunk:', chunk);
        console.log('📊 Total response data so far:', responseData);
        
        // Try to parse as JSON after each chunk
        try {
            const trimmedData = responseData.trim();
            const jsonResponse = JSON.parse(trimmedData);
            console.log('✅ Successfully parsed JSON response:', jsonResponse);
            
            if (!responseSent) {
                responseSent = true;
                res.json(jsonResponse);
                client.destroy();
            }
        } catch (e) {
            console.log('⏳ Waiting for complete JSON response...');
        }
    });
    
    client.on('end', () => {
        console.log('🔌 Connection ended by server');
        if (!responseSent && responseData) {
            try {
                const trimmedData = responseData.trim();
                const jsonResponse = JSON.parse(trimmedData);
                console.log('✅ Parsed JSON after connection end:', jsonResponse);
                responseSent = true;
                res.json(jsonResponse);
            } catch (e) {
                console.error('❌ Failed to parse JSON after connection end:', e.message);
                if (!responseSent) {
                    responseSent = true;
                    res.status(500).json({ 
                        status: 'error', 
                        error_message: 'Invalid JSON response: ' + responseData 
                    });
                }
            }
        }
    });
    
    client.on('close', () => {
        console.log('🔌 Connection closed');
        if (!responseSent && responseData) {
            try {
                const trimmedData = responseData.trim();
                const jsonResponse = JSON.parse(trimmedData);
                console.log('✅ Parsed JSON after connection close:', jsonResponse);
                responseSent = true;
                res.json(jsonResponse);
            } catch (e) {
                console.error('❌ Failed to parse JSON after connection close:', e.message);
                if (!responseSent) {
                    responseSent = true;
                    res.status(500).json({ 
                        status: 'error', 
                        error_message: 'Connection closed with invalid response: ' + responseData 
                    });
                }
            }
        } else if (!responseSent) {
            console.log('❌ Connection closed without any data');
            responseSent = true;
            res.status(500).json({ 
                status: 'error', 
                error_message: 'Connection closed without response' 
            });
        }
    });
    
    client.on('error', (err) => {
        console.error('❌ Connection error:', err);
        if (!responseSent) {
            responseSent = true;
            res.status(500).json({ 
                status: 'error', 
                error_message: 'Failed to connect to file system server: ' + err.message 
            });
        }
    });
    
    setTimeout(() => {
        if (!responseSent) {
            console.log('⏰ Request timeout after 15 seconds');
            console.log('📊 Data received before timeout:', responseData);
            client.destroy();
            responseSent = true;
            res.status(500).json({ 
                status: 'error', 
                error_message: 'Request timeout after 15 seconds. Data received: ' + responseData 
            });
        }
    }, 15000);
});

app.get('/health', (req, res) => {
    res.json({ status: 'OK', message: 'Proxy server is running' });
});

app.listen(PORT, () => {
    console.log('🚀 OMNI File System UI running on http://localhost:' + PORT);
    console.log('📡 Proxy server forwarding requests to C++ server on port 8081');
    console.log('🔍 Enhanced logging enabled - check console for detailed communication');
});