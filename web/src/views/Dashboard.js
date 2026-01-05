import React, { useState, useEffect } from 'react';
import { motion } from 'framer-motion';
import { MdArrowBack } from 'react-icons/md';
import { useNavigate } from 'react-router-dom';
import { LineChart, Line, XAxis, YAxis, CartesianGrid, Tooltip, ResponsiveContainer } from 'recharts';

import { apiService } from '../services/api';

const Dashboard = () => {
    const navigate = useNavigate();
    const [timeRange, setTimeRange] = useState('Week');
    const [data, setData] = useState([]);
    const [rooms, setRooms] = useState([]);
    const [loading, setLoading] = useState(true);

    useEffect(() => {
        