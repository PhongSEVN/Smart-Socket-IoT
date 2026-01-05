import { API_BASE_URL } from '../constants/api';

const getHeaders = () => {
    const token = localStorage.getItem('token');
    return {
        'Content-Type': 'application/json',
        ...(token ? { 'Authorization': `Bearer ${token}` } : {})
    };
};

export const apiService = {
    auth: {
        login: async (email, password) => {
            const response = await fetch(`${API_BASE_URL}/auth/login`, {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ email, password })
            });
            if (!response.ok) throw new Error('Login failed');
            return response.json();
        },
        register: async (data) => {
            const response = await fetch(`${API_BASE_URL}/auth/register`, {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify(data)
            });
            if (!response.ok) throw new Error('Registration failed');
            return response.json();
        }
    },
    spaces: {
        getAll: async () => {
            const response = await fetch(`${API_BASE_URL}/spaces`, { headers: getHeaders() });
            if (!response.ok) throw new Error('Failed to fetch spaces');
            return response.json();
        },
        getById: async (id) => {
            const response = await fetch(`${API_BASE_URL}/spaces/${id}`, { headers: getHeaders() });
            if (!response.ok) throw new Error('Failed to fetch space');
            return response.json();
        },
        create: async (spaceData) => {
            const response = await fetch(`${API_BASE_URL}/spaces`, {
                method: 'POST',
                headers: getHeaders(),
                body: JSON.stringify(spaceData)
            });
            if (!response.ok) throw new Error('Failed to create space');
            return response.json();
        }
    },
    rooms: {
        getAll: async (spaceId) => {
            const url = spaceId
                ? `${API_BASE_URL}/spaces/${spaceId}/rooms`
                : `${API_BASE_URL}/rooms`; 