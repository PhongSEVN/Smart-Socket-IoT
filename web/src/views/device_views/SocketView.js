import React, { useState, useEffect } from 'react';
import { MdArrowBack, MdTimer, MdBolt } from 'react-icons/md';
import { BsLightningFill } from 'react-icons/bs';
import { apiService } from '../../services/api';
import { API_BASE_URL } from '../../constants/api';
import ScenesList from './ScenesList';

const SocketView = ({ deviceId, onBack }) => {
    const [isOn, setIsOn] = useState(false);
    const [power, setPower] = useState(0.0);
    const [history, setHistory] = useState(new Array(20).fill(0));
    const [showTimerModal, setShowTimerModal] = useState(false);
    const [timerInput, setTimerInput] = useState(10);

    