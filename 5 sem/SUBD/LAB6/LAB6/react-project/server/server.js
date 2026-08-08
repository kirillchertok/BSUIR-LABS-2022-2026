import express from 'express'
import { config } from 'dotenv'
import bodyParser from 'body-parser'
import router from './router/router.js'
import cookieParser from 'cookie-parser';
import cors from 'cors';
import db from './db/db.js';

config()

const app = express()
const port = process.env.PORT || 4000

app.use(cors({
  origin: process.env.CLIENT_URL,
  credentials: true,
}));

app.use(bodyParser.json())
app.use(cookieParser())

app.use('/api', router)


const start = async () => {
    try {
      await db.pool.connect();
      app.listen(port, () => console.log(`Listening on port ${port}`))
    }
    catch (e) {
      console.error('Error starting server:', error);
    }
}

await start()