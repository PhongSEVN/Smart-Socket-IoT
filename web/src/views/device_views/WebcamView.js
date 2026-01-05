import React, { useState } from 'react';
import { MdArrowBack } from 'react-icons/md';
import { BsToggle2Off, BsToggle2On } from 'react-icons/bs';
import ScenesList from './ScenesList';

const WebcamView = ({ deviceId, onBack }) => {
    const [isOn, setIsOn] = useState(true);
    const [isRecording, setIsRecording] = useState(false);
    const [resolution, setResolution] = useState('1080p');

    const webcamImg = require('../../assets/img/devices/webcam.png');

    return (
        <div style={styles.detailContainer}>
            <div style={styles.leftCol}>
                <div style={styles.breadCrumb}>
                    <div style={styles.backButton} onClick={onBack}> <MdArrowBack /> </div>
                    <div style={{ marginLeft: '15px' }}>
                        <div style={styles.crumbLabel}>Living room</div>
                        <div style={styles.crumbTitle}>Webcam</div>
                    </div>
                </div>

                <div style={styles.productDisplay}>
                    <div style={styles.circleBg}></div>
                    <img src={webcamImg} alt="Webcam" style={styles.productImage} />
                </div>

                <div style={styles.controlsSection}>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Power</span>
                        <div onClick={() => setIsOn(!isOn)} style={{ cursor: 'pointer' }}>
                            {isOn ? <BsToggle2On size={30} color="#2B6FF4" /> : <BsToggle2Off size={30} color="#E0E5F2" />}
                        </div>
                    </div>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Recording</span>
                        <button
                            onClick={() => setIsRecording(!isRecording)}
                            style={{
                                ...styles.tempBtn,
                                backgroundColor: isRecording ? '#FF4757' : '#fff',
                                color: isRecording ? '#fff' : '#2B6FF4',
                                borderColor: isRecording ? '#FF4757' : '#2B6FF4',
                                width: 'auto',
                                padding: '10px 20px',
                                borderRadius: '12px'
                            }}
                        >
                            {isRecording ? '⏹ Stop' : '⏺ Record'}
                        </button>
                    </div>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Resolution</span>
                        <select
                            value={resolution}
                            onChange={(e) => setResolution(e.target.value)}
                            style={{
                                padding: '10px 15px',
                                borderRadius: '12px',
                                border: '1px solid #F4F7FE',
                                backgroundColor: '#F4F7FE',
                                color: '#2B3674',
                                fontWeight: '600',
                                cursor: 'pointer'
                            }}
                        >
                            <option value="720p">720p</option>
                            <option value="1080p">1080p</option>
                            <option value="4K">4K</option>
                        </select>
                    </div>
                </div>
            </div>
            <div style={styles.rightCol}>
                <div style={styles.spotifyCard}>
                    <div style={{ fontWeight: '700', marginBottom: '15px', color: '#2B3674' }}>Live Preview</div>
                    <div style={{
                        width: '100%',
                        height: '200px',
                        backgroundColor: '#000',
                        borderRadius: '15px',
                        display: 'flex',
                        alignItems: 'center',
                        justifyContent: 'center',
                        color: '#fff'
                    }}>
                        {isOn ? '📹 Live Feed' : '📴 Camera Off'}
                    </div>
                </div>
                <ScenesList limit={2} />
            </div>
        </div>
    );
};

const styles = {
    detailContainer: {
        display: 'flex',
        gap: '40px',
        height: '100%'
    },
    leftCol: {
        flex: 1,
        borderRight: '1px solid #F4F7FE',
        paddingRight: '40px',
        display: 'flex',
        flexDirection: 'column'
    },
    rightCol: {
        flex: 1,
        display: 'flex',
        flexDirection: 'column',
        gap: '30px'
    },
    breadCrumb: {
        display: 'flex',
        alignItems: 'center',
        marginBottom: '40px'
    },
    backButton: {
        width: '40px',
        height: '40px',
        borderRadius: '12px',
        backgroundColor: '#F4F7FE',
        display: 'flex',
        alignItems: 'center',
        justifyContent: 'center',
        cursor: 'pointer',
        color: '#2B3674'
    },
    crumbLabel: {
        fontSize: '12px',
        color: '#A3AED0'
    },
    crumbTitle: {
        fontSize: '20px',
        fontWeight: '700',
        color: '#2B3674'
    },
    productDisplay: {
        position: 'relative',
        flex: 1,
        display: 'flex',
        alignItems: 'center',
        justifyContent: 'center',
        minHeight: '300px'
    },
    circleBg: {
        position: 'absolute',
        width: '300px',
        height: '300px',
        borderRadius: '50%',
        border: '1px solid #F4F7FE',
        zIndex: 1
    },
    productImage: {
        position: 'relative',
        zIndex: 2,
        width: '200px',
        height: '250px',
        objectFit: 'contain'
    },
    controlsSection: {
        display: 'flex',
        flexDirection: 'column',
        gap: '25px',
        paddingBottom: '20px'
    },
    controlRow: {
        display: 'flex',
        justifyContent: 'space-between',
        alignItems: 'center'
    },
    controlLabel: {
        fontSize: '16px',
        fontWeight: '500',
        color: '#2B3674'
    },
    spotifyCard: {
        backgroundColor: '#fff',
        borderRadius: '20px',
        padding: '20px',
        boxShadow: '0 10px 30px rgba(0,0,0,0.05)',
        border: '1px solid #F4F7FE'
    },
    tempBtn: {
        