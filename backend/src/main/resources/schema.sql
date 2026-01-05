-- PostgreSQL Database Schema for Smart Home Application
-- Based on the Frontend Architecture: Spaces, Rooms, Devices, Members, Settings

-- 1. USERS Table
-- Stores global user information
CREATE TABLE IF NOT EXISTS users (
    id SERIAL PRIMARY KEY,
    email VARCHAR(255) UNIQUE NOT NULL,
    password_hash VARCHAR(255) NOT NULL,
    full_name VARCHAR(100),
    avatar_url TEXT,
    created_at TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    deleted_at TIMESTAMP WITH TIME ZONE -- Soft delete timestamp
);

-- 2. SPACES Table
-- Represents a "Home" or "Office" environment
CREATE TABLE IF NOT EXISTS spaces (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL, -- e.g., "My Home"
    address TEXT,               -- e.g., "11-5 Raddington Rd..."
    owner_id INTEGER REFERENCES users(id) ON DELETE CASCADE,
    created_at TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    deleted_at TIMESTAMP WITH TIME ZONE -- Soft delete timestamp
);

-- 3. SPACE_MEMBERS Table
-- Manages Many-to-Many relationship between Users and Spaces
-- Handles roles/permissions (Owner, Member, Guest)
CREATE TABLE IF NOT EXISTS space_members (
    space_id INTEGER REFERENCES spaces(id) ON DELETE CASCADE,
    user_id INTEGER REFERENCES users(id) ON DELETE CASCADE,
    role VARCHAR(50) DEFAULT 'member', -- 'owner', 'admin', 'member'
    joined_at TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    deleted_at TIMESTAMP WITH TIME ZONE, -- Soft delete timestamp (for removing members)
    PRIMARY KEY (space_id, user_id)
);

-- 4. SPACE_SETTINGS Table
-- Stores configuration specific to a Space (Step 6 of Wizard)
CREATE TABLE IF NOT EXISTS space_settings (
    space_id INTEGER PRIMARY KEY REFERENCES spaces(id) ON DELETE CASCADE,
    temperature_unit VARCHAR(5) DEFAULT 'C', -- 'C' or 'F'
    notifications_enabled BOOLEAN DEFAULT TRUE,
    energy_saver_mode BOOLEAN DEFAULT FALSE,
    voice_control_enabled BOOLEAN DEFAULT FALSE,
    updated_at TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    deleted_at TIMESTAMP WITH TIME ZONE -- Soft delete timestamp
);

-- 5. ROOMS Table
-- Organizes devices within a space (Step 3 of Wizard)
CREATE TABLE IF NOT EXISTS rooms (
    id SERIAL PRIMARY KEY,
    space_id INTEGER REFERENCES spaces(id) ON DELETE CASCADE,
    name VARCHAR(100) NOT NULL, -- e.g., "Living Room"
    type VARCHAR(50),           -- e.g., "living_room", "bedroom", "kitchen"
    created_at TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    deleted_at TIMESTAMP WITH TIME ZONE -- Soft delete timestamp
);

-- 6. DEVICES Table
-- Represents physical IoT devices (Step 4 of Wizard)
CREATE TABLE IF NOT EXISTS devices (
    id SERIAL PRIMARY KEY,
    space_id INTEGER REFERENCES spaces(id) ON DELETE CASCADE,
    room_id INTEGER REFERENCES rooms(id) ON DELETE SET NULL, -- Can be null if unassigned
    
    name VARCHAR(100) NOT NULL, -- e.g., "Smart Lamp"
    type VARCHAR(50) NOT NULL,  -- e.g., "lamp", "ac", "speaker"
    manufacturer VARCHAR(100),
    model_number VARCHAR(100),
    serial_number VARCHAR(100) UNIQUE,
    
    image_url TEXT,             -- For UI visualization
    
    is_connected BOOLEAN DEFAULT FALSE, -- Connection status
    is_on BOOLEAN DEFAULT FALSE,        -- Power status
    
    -- JSONB for flexible device-specific settings 
    -- e.g., { "brightness": 80, "color": "#FF0000", "volume": 50, "temperature": 24 }
    configuration JSONB DEFAULT '{}',
    
    created_at TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    last_seen_at TIMESTAMP WITH TIME ZONE,
    deleted_at TIMESTAMP WITH TIME ZONE -- Soft delete timestamp
);

-- 7. DEVICE_LOGS Table (Optional/Advanced)
-- For tracking history or statistics
CREATE TABLE IF NOT EXISTS device_logs (
    id BIGSERIAL PRIMARY KEY,
    device_id INTEGER REFERENCES devices(id) ON DELETE CASCADE,
    event_type VARCHAR(50), -- 'status_change', 'error', 'firmware_update'
    event_data JSONB,       -- details
    created_at TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    deleted_at TIMESTAMP WITH TIME ZONE -- Soft delete timestamp
);

-- Indexes for Performance
CREATE INDEX IF NOT EXISTS idx_space_members_user ON space_members(user_id);
CREATE INDEX IF NOT EXISTS idx_rooms_space ON rooms(space_id);
CREATE INDEX IF NOT EXISTS idx_devices_room ON devices(room_id);
CREATE INDEX IF NOT EXISTS idx_devices_space ON devices(space_id);

-- Indexes for soft delete queries
CREATE INDEX IF NOT EXISTS idx_users_deleted_at ON users(deleted_at);
CREATE INDEX IF NOT EXISTS idx_spaces_deleted_at ON spaces(deleted_at);
CREATE INDEX IF NOT EXISTS idx_space_members_deleted_at ON space_members(deleted_at);
CREATE INDEX IF NOT EXISTS idx_rooms_deleted_at ON rooms(deleted_at);
CREATE INDEX IF NOT EXISTS idx_devices_deleted_at ON devices(deleted_at);
CREATE INDEX IF NOT EXISTS idx_device_logs_deleted_at ON device_logs(deleted_at);

-- View for active users (excluding soft deleted)
CREATE VIEW active_users AS
SELECT * FROM users WHERE deleted_at IS NULL;

-- View for active spaces
CREATE VIEW active_spaces AS
SELECT * FROM spaces WHERE deleted_at IS NULL;

-- View for active space members
CREATE VIEW active_space_members AS
SELECT * FROM space_members WHERE deleted_at IS NULL;

-- View for active rooms
CREATE VIEW active_rooms AS
SELECT * FROM rooms WHERE deleted_at IS NULL;

-- View for active devices
CREATE VIEW active_devices AS
SELECT * FROM devices WHERE deleted_at IS NULL;

-- View for active device logs
CREATE VIEW active_device_logs AS
SELECT * FROM device_logs WHERE deleted_at IS NULL;
