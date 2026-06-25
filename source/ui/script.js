let currentSessionId = null;
let requestCounter = 1;

// Enhanced request function with detailed logging
async function sendRequest(requestData) {
    try {
        console.log('🔄 Sending request:', requestData);
        
        const response = await fetch('/api', {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify(requestData)
        });
        
        console.log('📨 Raw response status:', response.status);
        
        if (!response.ok) {
            const errorText = await response.text();
            console.error('❌ HTTP error:', response.status, errorText);
            
            try {
                const errorData = JSON.parse(errorText);
                throw new Error(`HTTP ${response.status}: ${errorData.error_message || errorText}`);
            } catch (e) {
                throw new Error(`HTTP ${response.status}: ${errorText}`);
            }
        }
        
        const responseText = await response.text();
        console.log('📥 Raw response text:', responseText);
        
        let responseData;
        try {
            responseData = JSON.parse(responseText);
            console.log('✅ Parsed JSON response:', responseData);
        } catch (parseError) {
            console.error('❌ JSON parse error:', parseError);
            throw new Error('Invalid JSON response from server: ' + responseText);
        }
        
        logResponse(requestData.operation, responseData);
        return responseData;
        
    } catch (error) {
        console.error('❌ Request failed:', error);
        const errorResponse = {
            status: 'error',
            error_message: error.message
        };
        logResponse(requestData.operation, errorResponse);
        return errorResponse;
    }
}

// Loading animation helper
function showLoadingAnimation(button) {
    const originalText = button.innerHTML;
    button.innerHTML = '<div class="loading">⏳ Processing...</div>';
    button.disabled = true;
    return () => {
        button.innerHTML = originalText;
        button.disabled = false;
    };
}

function showSuccessAnimation(element) {
    element.classList.add('bounce-in');
    setTimeout(() => element.classList.remove('bounce-in'), 1000);
}

// Login function
async function login() {
    const username = document.getElementById('username').value;
    const password = document.getElementById('password').value;
    
    if (!username || !password) {
        showNotification('Please enter both username and password', 'error');
        return;
    }
    
    const loginBtn = document.querySelector('#login-section button');
    const resetButton = showLoadingAnimation(loginBtn);
    
    const requestData = {
        operation: 'user_login',
        request_id: 'login_' + requestCounter++,
        parameters: {
            username: username,
            password: password
        }
    };
    
    try {
        const response = await sendRequest(requestData);
        
        if (response.status === 'success' && response.data && response.data.session_id) {
            currentSessionId = response.data.session_id;
            document.getElementById('login-section').style.display = 'none';
            document.getElementById('user-info').style.display = 'block';
            document.getElementById('main-content').style.display = 'block';
            document.getElementById('welcome-message').textContent = `Welcome, ${username}! ✨`;
            
            showSuccessAnimation(document.getElementById('user-info'));
            showNotification('🎉 Login successful!', 'success');
        } else {
            showNotification('❌ Login failed: ' + (response.error_message || 'Unknown error'), 'error');
        }
    } catch (error) {
        showNotification('💥 Login request failed: ' + error.message, 'error');
    } finally {
        resetButton();
    }
}

function logout() {
    currentSessionId = null;
    document.getElementById('login-section').style.display = 'block';
    document.getElementById('user-info').style.display = 'none';
    document.getElementById('main-content').style.display = 'none';
    document.getElementById('response-log').innerHTML = '';
    showNotification('Logged out successfully', 'success');
}

// File Operations
async function createFile() {
    if (!currentSessionId) {
        showNotification('🔒 Please login first', 'error');
        return;
    }
    
    const path = document.getElementById('create-path').value;
    const data = document.getElementById('create-data').value;
    
    if (!path) {
        showNotification('📝 Please enter a file path', 'error');
        return;
    }
    
    const requestData = {
        operation: 'file_create',
        request_id: 'create_' + requestCounter++,
        session_id: currentSessionId,
        parameters: {
            path: path,
            data: data || ''
        }
    };
    
    const createBtn = event.target;
    const resetButton = showLoadingAnimation(createBtn);
    
    try {
        const response = await sendRequest(requestData);
        
        if (response.status === 'success') {
            showSuccessAnimation(createBtn);
            showNotification('✅ File created successfully!', 'success');
        } else {
            showNotification('❌ File creation failed: ' + response.error_message, 'error');
        }
    } catch (error) {
        showNotification('💥 File creation request failed: ' + error.message, 'error');
    } finally {
        resetButton();
    }
}

async function readFile() {
    if (!currentSessionId) {
        showNotification('🔒 Please login first', 'error');
        return;
    }
    
    const path = document.getElementById('read-path').value;
    
    if (!path) {
        showNotification('📝 Please enter a file path', 'error');
        return;
    }
    
    const requestData = {
        operation: 'file_read',
        request_id: 'read_' + requestCounter++,
        session_id: currentSessionId,
        parameters: {
            path: path
        }
    };
    
    const readBtn = event.target;
    const resetButton = showLoadingAnimation(readBtn);
    
    try {
        const response = await sendRequest(requestData);
        
        if (response.status === 'success' && response.data) {
            document.getElementById('read-result').textContent = response.data.data || 'File is empty';
            showSuccessAnimation(readBtn);
            showNotification('✅ File read successfully!', 'success');
        } else {
            document.getElementById('read-result').textContent = 'Error: ' + (response.error_message || 'Failed to read file');
            showNotification('❌ File read failed: ' + response.error_message, 'error');
        }
    } catch (error) {
        document.getElementById('read-result').textContent = 'Error: ' + error.message;
        showNotification('💥 File read request failed: ' + error.message, 'error');
    } finally {
        resetButton();
    }
}

async function deleteFile() {
    if (!currentSessionId) {
        showNotification('🔒 Please login first', 'error');
        return;
    }
    
    const path = document.getElementById('delete-path').value;
    
    if (!path) {
        showNotification('📝 Please enter a file path', 'error');
        return;
    }
    
    if (!confirm(`Are you sure you want to delete ${path}?`)) {
        return;
    }
    
    const requestData = {
        operation: 'file_delete',
        request_id: 'delete_' + requestCounter++,
        session_id: currentSessionId,
        parameters: {
            path: path
        }
    };
    
    const deleteBtn = event.target;
    const resetButton = showLoadingAnimation(deleteBtn);
    
    try {
        const response = await sendRequest(requestData);
        
        if (response.status === 'success') {
            showSuccessAnimation(deleteBtn);
            showNotification('✅ File deleted successfully!', 'success');
        } else {
            showNotification('❌ File deletion failed: ' + response.error_message, 'error');
        }
    } catch (error) {
        showNotification('💥 File deletion request failed: ' + error.message, 'error');
    } finally {
        resetButton();
    }
}

// NEW: File Edit function
async function editFile() {
    if (!currentSessionId) {
        showNotification('🔒 Please login first', 'error');
        return;
    }
    
    const path = document.getElementById('edit-path').value;
    const data = document.getElementById('edit-data').value;
    const index = document.getElementById('edit-index').value;
    
    if (!path || !data) {
        showNotification('📝 Please enter file path and data', 'error');
        return;
    }
    
    const requestData = {
        operation: 'file_edit',
        request_id: 'edit_' + requestCounter++,
        session_id: currentSessionId,
        parameters: {
            path: path,
            data: data,
            index: parseInt(index) || 0
        }
    };
    
    const editBtn = event.target;
    const resetButton = showLoadingAnimation(editBtn);
    
    try {
        const response = await sendRequest(requestData);
        
        if (response.status === 'success') {
            showSuccessAnimation(editBtn);
            showNotification('✅ File edited successfully!', 'success');
        } else {
            showNotification('❌ File edit failed: ' + response.error_message, 'error');
        }
    } catch (error) {
        showNotification('💥 File edit request failed: ' + error.message, 'error');
    } finally {
        resetButton();
    }
}

async function renameFile(event) {
    console.log('=== 🚨 RENAME FILE FUNCTION START 🚨 ===');
    
    // Debug: Check if we're even reaching this point
    debugger; // This will pause execution
    
    try {
        // Step 1: Check session
        console.log('1. Session check:', currentSessionId);
        if (!currentSessionId) {
            console.log('❌ FAIL: No session ID');
            showNotification('🔒 Please login first', 'error');
            return;
        }

        // Step 2: Get input values
        const oldPathEl = document.getElementById('old-path');
        const newPathEl = document.getElementById('new-path');
        console.log('2. DOM Elements:', { oldPathEl, newPathEl });
        
        if (!oldPathEl || !newPathEl) {
            console.log('❌ FAIL: Input elements not found');
            return;
        }

        const oldPath = oldPathEl.value;
        const newPath = newPathEl.value;
        console.log('3. Input values:', { oldPath, newPath });

        if (!oldPath || !newPath) {
            console.log('❌ FAIL: Empty paths');
            showNotification('📝 Please enter both old and new paths', 'error');
            return;
        }

        // Step 3: Create request
        const requestData = {
            operation: 'file_rename',
            request_id: 'rename_' + requestCounter++,
            session_id: currentSessionId,
            parameters: {
                old_path: oldPath,
                new_path: newPath
            }
        };
        console.log('4. Request data:', requestData);

        // Step 4: Make the request
        console.log('5. Making API call...');
        const response = await sendRequest(requestData);
        console.log('6. API response:', response);

        // Step 5: Handle response
        if (response.status === 'success') {
            console.log('✅ SUCCESS: File renamed');
            showNotification('✅ File renamed successfully!', 'success');
        } else {
            console.log('❌ FAIL: Backend error:', response.error_message);
            showNotification('❌ File rename failed: ' + response.error_message, 'error');
        }

    } catch (error) {
        console.error('💥 CATCH: Unexpected error:', error);
        console.error('💥 Error stack:', error.stack);
        showNotification('💥 Unexpected error: ' + error.message, 'error');
    } finally {
        console.log('=== 🏁 RENAME FILE FUNCTION END 🏁 ===');
    }
}
// NEW: File Truncate function
async function truncateFile() {
    if (!currentSessionId) {
        showNotification('🔒 Please login first', 'error');
        return;
    }
    
    const path = document.getElementById('truncate-path').value;
    
    if (!path) {
        showNotification('📝 Please enter a file path', 'error');
        return;
    }
    
    if (!confirm(`Are you sure you want to truncate ${path}? This will erase all content.`)) {
        return;
    }
    
    const requestData = {
        operation: 'file_truncate',
        request_id: 'truncate_' + requestCounter++,
        session_id: currentSessionId,
        parameters: {
            path: path
        }
    };
    
    const truncateBtn = event.target;
    const resetButton = showLoadingAnimation(truncateBtn);
    
    try {
        const response = await sendRequest(requestData);
        
        if (response.status === 'success') {
            showSuccessAnimation(truncateBtn);
            showNotification('✅ File truncated successfully!', 'success');
        } else {
            showNotification('❌ File truncate failed: ' + response.error_message, 'error');
        }
    } catch (error) {
        showNotification('💥 File truncate request failed: ' + error.message, 'error');
    } finally {
        resetButton();
    }
}

// Directory Operations
async function createDirectory() {
    if (!currentSessionId) {
        showNotification('🔒 Please login first', 'error');
        return;
    }
    
    const path = document.getElementById('create-dir-path').value;
    
    if (!path) {
        showNotification('📝 Please enter a directory path', 'error');
        return;
    }
    
    const requestData = {
        operation: 'dir_create',
        request_id: 'dir_create_' + requestCounter++,
        session_id: currentSessionId,
        parameters: {
            path: path
        }
    };
    
    const createDirBtn = event.target;
    const resetButton = showLoadingAnimation(createDirBtn);
    
    try {
        const response = await sendRequest(requestData);
        
        if (response.status === 'success') {
            showSuccessAnimation(createDirBtn);
            showNotification('✅ Directory created successfully!', 'success');
        } else {
            showNotification('❌ Directory creation failed: ' + response.error_message, 'error');
        }
    } catch (error) {
        showNotification('💥 Directory creation request failed: ' + error.message, 'error');
    } finally {
        resetButton();
    }
}

async function listDirectory() {
    if (!currentSessionId) {
        showNotification('🔒 Please login first', 'error');
        return;
    }
    
    const path = document.getElementById('list-dir-path').value || '/';
    
    const requestData = {
        operation: 'dir_list',
        request_id: 'dir_list_' + requestCounter++,
        session_id: currentSessionId,
        parameters: {
            path: path
        }
    };
    
    const listDirBtn = event.target;
    const resetButton = showLoadingAnimation(listDirBtn);
    
    try {
        const response = await sendRequest(requestData);
        
        if (response.status === 'success') {
            let displayData = response.data;
            
            if (typeof response.data === 'string') {
                try {
                    displayData = JSON.parse(response.data);
                } catch (e) {
                    displayData = { raw_data: response.data };
                }
            }
            
            // Format the directory listing nicely
            let formattedOutput = `📁 Directory: ${path}\n\n`;
            
            if (displayData.directories) {
                let dirs = displayData.directories;
                if (typeof dirs === 'string') {
                    try {
                        dirs = JSON.parse(dirs);
                    } catch (e) {
                        dirs = [dirs];
                    }
                }
                
                if (Array.isArray(dirs) && dirs.length > 0) {
                    formattedOutput += "📂 Directories:\n";
                    dirs.forEach(dir => {
                        formattedOutput += `  📁 ${dir}\n`;
                    });
                    formattedOutput += "\n";
                }
            }
            
            // You might want to add files listing here when your backend supports it
            if (displayData.files) {
                let files = displayData.files;
                if (typeof files === 'string') {
                    try {
                        files = JSON.parse(files);
                    } catch (e) {
                        files = [files];
                    }
                }
                
                if (Array.isArray(files) && files.length > 0) {
                    formattedOutput += "📄 Files:\n";
                    files.forEach(file => {
                        formattedOutput += `  📄 ${file}\n`;
                    });
                }
            }
            
            if (!displayData.directories && !displayData.files) {
                formattedOutput += "📭 Directory is empty";
            }
            
            document.getElementById('list-dir-result').textContent = formattedOutput;
            showSuccessAnimation(listDirBtn);
            showNotification('✅ Directory listed successfully!', 'success');
        } else {
            document.getElementById('list-dir-result').textContent = 'Error: ' + (response.error_message || 'Directory listing failed');
            showNotification('❌ Directory listing failed: ' + response.error_message, 'error');
        }
    } catch (error) {
        document.getElementById('list-dir-result').textContent = 'Error: ' + error.message;
        showNotification('💥 Directory listing request failed: ' + error.message, 'error');
    } finally {
        resetButton();
    }
}

async function deleteDirectory() {
    if (!currentSessionId) {
        showNotification('🔒 Please login first', 'error');
        return;
    }
    
    const path = document.getElementById('delete-dir-path').value;
    
    if (!path) {
        showNotification('📝 Please enter a directory path', 'error');
        return;
    }
    
    if (!confirm(`Are you sure you want to delete directory ${path} and all its contents?`)) {
        return;
    }
    
    const requestData = {
        operation: 'dir_delete',
        request_id: 'dir_delete_' + requestCounter++,
        session_id: currentSessionId,
        parameters: {
            path: path
        }
    };
    
    const deleteDirBtn = event.target;
    const resetButton = showLoadingAnimation(deleteDirBtn);
    
    try {
        const response = await sendRequest(requestData);
        
        if (response.status === 'success') {
            showSuccessAnimation(deleteDirBtn);
            showNotification('✅ Directory deleted successfully!', 'success');
        } else {
            showNotification('❌ Directory deletion failed: ' + response.error_message, 'error');
        }
    } catch (error) {
        showNotification('💥 Directory deletion request failed: ' + error.message, 'error');
    } finally {
        resetButton();
    }
}

// System Operations
async function getStats() {
    if (!currentSessionId) {
        showNotification('🔒 Please login first', 'error');
        return;
    }
    
    const requestData = {
        operation: 'get_stats',
        request_id: 'stats_' + requestCounter++,
        session_id: currentSessionId
    };
    
    const statsBtn = event.target;
    const resetButton = showLoadingAnimation(statsBtn);
    
    try {
        const response = await sendRequest(requestData);
        
        if (response.status === 'success') {
            const stats = response.data;
            let formattedStats = `📊 System Statistics:\n\n`;
            
            if (stats.total_size) formattedStats += `💾 Total Size: ${stats.total_size} bytes\n`;
            if (stats.used_space) formattedStats += `📈 Used Space: ${stats.used_space} bytes\n`;
            if (stats.free_space) formattedStats += `📉 Free Space: ${stats.free_space} bytes\n`;
            if (stats.total_files) formattedStats += `📄 Total Files: ${stats.total_files}\n`;
            if (stats.total_users) formattedStats += `👥 Total Users: ${stats.total_users}\n`;
            if (stats.fragmentation) formattedStats += `🧩 Fragmentation: ${stats.fragmentation}%\n`;
            
            document.getElementById('stats-result').textContent = formattedStats;
            showSuccessAnimation(statsBtn);
            showNotification('✅ Stats retrieved successfully!', 'success');
        } else {
            document.getElementById('stats-result').textContent = 'Error: ' + (response.error_message || 'Failed to get stats');
            showNotification('❌ Stats retrieval failed: ' + response.error_message, 'error');
        }
    } catch (error) {
        document.getElementById('stats-result').textContent = 'Error: ' + error.message;
        showNotification('💥 Stats request failed: ' + error.message, 'error');
    } finally {
        resetButton();
    }
}

// NEW: Get Metadata function
async function getMetadata() {
    if (!currentSessionId) {
        showNotification('🔒 Please login first', 'error');
        return;
    }
    
    const path = document.getElementById('metadata-path').value;
    
    if (!path) {
        showNotification('📝 Please enter a file path', 'error');
        return;
    }
    
    const requestData = {
        operation: 'get_metadata',
        request_id: 'metadata_' + requestCounter++,
        session_id: currentSessionId,
        parameters: {
            path: path
        }
    };
    
    const metadataBtn = event.target;
    const resetButton = showLoadingAnimation(metadataBtn);
    
    try {
        const response = await sendRequest(requestData);
        
        if (response.status === 'success') {
            const meta = response.data;
            let formattedMeta = `🔍 Metadata for: ${path}\n\n`;
            
            if (meta.size) formattedMeta += `📏 Size: ${meta.size} bytes\n`;
            if (meta.blocks_used) formattedMeta += `🧱 Blocks Used: ${meta.blocks_used}\n`;
            if (meta.owner) formattedMeta += `👤 Owner: ${meta.owner}\n`;
            if (meta.created) formattedMeta += `📅 Created: ${meta.created}\n`;
            if (meta.modified) formattedMeta += `✏️ Modified: ${meta.modified}\n`;
            
            document.getElementById('metadata-result').textContent = formattedMeta;
            showSuccessAnimation(metadataBtn);
            showNotification('✅ Metadata retrieved successfully!', 'success');
        } else {
            document.getElementById('metadata-result').textContent = 'Error: ' + (response.error_message || 'Failed to get metadata');
            showNotification('❌ Metadata retrieval failed: ' + response.error_message, 'error');
        }
    } catch (error) {
        document.getElementById('metadata-result').textContent = 'Error: ' + error.message;
        showNotification('💥 Metadata request failed: ' + error.message, 'error');
    } finally {
        resetButton();
    }
}

// User Operations
async function listUsers() {
    if (!currentSessionId) {
        showNotification('🔒 Please login first', 'error');
        return;
    }
    
    const requestData = {
        operation: 'user_list',
        request_id: 'user_list_' + requestCounter++,
        session_id: currentSessionId
    };
    
    const listUsersBtn = event.target;
    const resetButton = showLoadingAnimation(listUsersBtn);
    
    try {
        const response = await sendRequest(requestData);
        
        if (response.status === 'success') {
            let usersData = response.data;
            
            if (response.data && typeof response.data.users === 'string') {
                try {
                    usersData = { users: JSON.parse(response.data.users) };
                } catch (e) {
                    usersData = { raw_users_data: response.data.users };
                }
            }
            
            let formattedUsers = `👥 User List:\n\n`;
            
            if (usersData.users && Array.isArray(usersData.users)) {
                usersData.users.forEach(user => {
                    if (typeof user === 'string') {
                        try {
                            const userObj = JSON.parse(user);
                            formattedUsers += `👤 ${userObj.username || user} (${userObj.role || 'user'})\n`;
                        } catch (e) {
                            formattedUsers += `👤 ${user}\n`;
                        }
                    } else {
                        formattedUsers += `👤 ${user.username || 'unknown'} (${user.role || 'user'})\n`;
                    }
                });
            } else {
                formattedUsers += 'No users found or data format not recognized';
            }
            
            document.getElementById('users-result').textContent = formattedUsers;
            showSuccessAnimation(listUsersBtn);
            showNotification('✅ Users listed successfully!', 'success');
        } else {
            document.getElementById('users-result').textContent = 'Error: ' + (response.error_message || 'User listing failed');
            showNotification('❌ User listing failed: ' + response.error_message, 'error');
        }
    } catch (error) {
        document.getElementById('users-result').textContent = 'Error: ' + error.message;
        showNotification('💥 User listing request failed: ' + error.message, 'error');
    } finally {
        resetButton();
    }
}

async function createUser() {
    if (!currentSessionId) {
        showNotification('🔒 Please login first', 'error');
        return;
    }
    
    const newUser = document.getElementById('new-username').value;
    const password = document.getElementById('new-password').value;
    const role = document.getElementById('user-role').value;
    
    if (!newUser || !password) {
        showNotification('📝 Please enter both username and password', 'error');
        return;
    }
    
    const requestData = {
        operation: 'user_create',
        request_id: 'user_create_' + requestCounter++,
        session_id: currentSessionId,
        parameters: {
            admin_username: 'admin',
            admin_password: 'admin123', // You might want to get this from the current user
            new_user: newUser,
            password: password,
            role: role
        }
    };
    
    const createUserBtn = event.target;
    const resetButton = showLoadingAnimation(createUserBtn);
    
    try {
        const response = await sendRequest(requestData);
        
        if (response.status === 'success') {
            showSuccessAnimation(createUserBtn);
            showNotification('✅ User created successfully!', 'success');
        } else {
            showNotification('❌ User creation failed: ' + (response.error_message || 'Unknown error'), 'error');
        }
    } catch (error) {
        showNotification('💥 User creation request failed: ' + error.message, 'error');
    } finally {
        resetButton();
    }
}

async function deleteUser() {
    if (!currentSessionId) {
        showNotification('🔒 Please login first', 'error');
        return;
    }
    
    const targetUser = document.getElementById('delete-username').value;
    
    if (!targetUser) {
        showNotification('📝 Please enter a username to delete', 'error');
        return;
    }
    
    if (!confirm(`Are you sure you want to delete user ${targetUser}?`)) {
        return;
    }
    
    const requestData = {
        operation: 'user_delete',
        request_id: 'user_delete_' + requestCounter++,
        session_id: currentSessionId,
        parameters: {
            admin_username: 'admin',
            target_user: targetUser
        }
    };
    
    const deleteUserBtn = event.target;
    const resetButton = showLoadingAnimation(deleteUserBtn);
    
    try {
        const response = await sendRequest(requestData);
        
        if (response.status === 'success') {
            showSuccessAnimation(deleteUserBtn);
            showNotification('✅ User deleted successfully!', 'success');
        } else {
            showNotification('❌ User deletion failed: ' + (response.error_message || 'Unknown error'), 'error');
        }
    } catch (error) {
        showNotification('💥 User deletion request failed: ' + error.message, 'error');
    } finally {
        resetButton();
    }
}

// UI Helper Functions
function openTab(tabName) {
    const tabContents = document.getElementsByClassName('tab-content');
    for (let i = 0; i < tabContents.length; i++) {
        tabContents[i].classList.remove('active');
    }
    
    const tabButtons = document.getElementsByClassName('tab-button');
    for (let i = 0; i < tabButtons.length; i++) {
        tabButtons[i].classList.remove('active');
    }
    
    document.getElementById(tabName).classList.add('active');
    event.currentTarget.classList.add('active');
}

function logResponse(operation, response) {
    const responseLog = document.getElementById('response-log');
    const responseItem = document.createElement('div');
    responseItem.className = `response-item ${response.status === 'success' ? 'response-success' : 'response-error'}`;
    
    const timestamp = new Date().toLocaleTimeString();
    responseItem.innerHTML = `
        <strong>[${timestamp}] ${operation}:</strong> ${response.status}
        ${response.error_message ? `<br><em>Error: ${response.error_message}</em>` : ''}
        ${response.data ? `<br>Data: ${JSON.stringify(response.data)}` : ''}
    `;
    
    responseLog.appendChild(responseItem);
    responseLog.scrollTop = responseLog.scrollHeight;
}

function showNotification(message, type) {
    // Create a simple notification system
    const notification = document.createElement('div');
    notification.className = `notification ${type}`;
    notification.textContent = message;
    notification.style.cssText = `
        position: fixed;
        top: 20px;
        right: 20px;
        padding: 15px 20px;
        border-radius: 5px;
        color: white;
        font-weight: bold;
        z-index: 1000;
        ${type === 'success' ? 'background-color: #4CAF50;' : 'background-color: #f44336;'}
    `;
    
    document.body.appendChild(notification);
    
    setTimeout(() => {
        document.body.removeChild(notification);
    }, 3000);
}

// Initialize the UI
document.addEventListener('DOMContentLoaded', function() {
    // Set default credentials for testing
    document.getElementById('username').value = 'admin';
    document.getElementById('password').value = 'admin123';
    
    // Add enter key support for login
    document.getElementById('password').addEventListener('keypress', function(e) {
        if (e.key === 'Enter') {
            login();
        }
    });
    
    // Add button styling
    const buttons = document.querySelectorAll('button');
    buttons.forEach(button => {
        if (button.textContent.includes('Delete')) {
            button.classList.add('danger');
        } else if (button.textContent.includes('Create') || button.textContent.includes('Login')) {
            button.classList.add('success');
        } else {
            button.classList.add('primary');
        }
    });
    
    // Add icons to UI elements
    const tabIcons = {
        'file-ops': '📄',
        'dir-ops': '📁', 
        'system-ops': '📊',
        'user-ops': '👥'
    };
    
    document.querySelectorAll('.tab-button').forEach(tab => {
        const tabName = tab.getAttribute('onclick').match(/'([^']+)'/)[1];
        if (tabIcons[tabName]) {
            tab.innerHTML = `${tabIcons[tabName]} ${tab.textContent}`;
        }
    });
});